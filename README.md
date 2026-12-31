# SpellCrafter

**English** · [Русский](README.ru.md) · [Architecture and implementation](docs/architecture.md)

**Gameplay Programmer** · Unreal Engine 5.7 · C++ · Blueprints · Gameplay Ability System · UMG

**[Download for Windows x64 · ZIP, 494 MiB](https://github.com/bereza07/SpellCrafterProject/releases/download/windows-2026-12-31/SpellCrafter-Windows-x64.zip)** · [Source code](Source/SpellCrafter) · [Release notes](https://github.com/bereza07/SpellCrafterProject/releases/tag/windows-2026-12-31)

Extract the entire archive and run `SpellCrafter.exe` in the `SpellCrafter-Windows` folder. No Unreal Engine installation is required.

SpellCrafter is a single-player, third-person action game. Players collect spell components as they fight through a castle. Combine **Projectile** and **Fire** to craft a fireball, add **MultiShot** to launch two at once, then add **Echo** to repeat the volley.

[![Three synchronized casts. Fireball launches one projectile, MultiShot launches two, and Echo repeats the pair.](media/comparison.gif)](media/reel.mp4)

**[Watch the 40-second gameplay reel](media/reel.mp4)** · [Crafting](media/craft.mp4) · [Drag & Drop](media/drag.mp4) · [Two fireballs](media/slots.mp4) · [Combat and loot](media/duel.mp4)

I built the crafting system, spell modifiers and inventory UI. Players can change an equipped spell without losing its key binding.

## Spell architecture

How does the game match a shape and element to a spell? How does equipping a sigil change the next shot? Follow one fireball from the first pickup to impact.

**[Crafting and modifiers in C++ and Blueprint →](docs/architecture.md)**

## Crafting a spell

The player drags a shape and an element into the crafting panel, then moves the result onto the spell bar. A shape determines how the player aims and casts. An element supplies the damage type and effects.

<p align="center">
  <img src="media/orb.png" width="56" alt="Projectile"> &nbsp; + &nbsp;
  <img src="media/fire.png" width="56" alt="Fire"> &nbsp; → &nbsp;
  <img src="media/fireball.png" width="56" alt="Fireball">
</p>

[![Combining Projectile and Fire, equipping Fireball and casting it](media/craft.gif)](media/craft.mp4)

The spell library contains **nine recipes**. Each shape (projectile, beam or nova) pairs with each element (fire, ice or electricity).

<details>
<summary>How a recipe becomes an inventory item</summary>

I use a `USpellDefinition` Data Asset for each recipe. It references the shape, element, ability class and default modifiers. `FindSpell()` matches the two input assets against the library. A failed lookup leaves both ingredients in place.

On success, `USpellCrafterComponent::CraftSpell()` creates an item with its own ID and runtime state.

```cpp
FItemInstance Result;
Result.ItemId = FGuid::NewGuid();
Result.Data = Def;
Result.RuntimeData = NewObject<USpellRuntimeData>(this);
Result.RuntimeData->InitializeFromDefinition(Def);
```

The component then clears the input slots, notifies the UI and publishes `Tutorial.CraftSpell.Crafted`. The tutorial listens through the Gameplay Message Subsystem.

</details>

## Combining modifiers

**MultiShot** changes how many projectiles a cast creates and where they start. **Echo** schedules another volley. Since the repeat uses the same spawn logic, it inherits the extra projectile. In the inventory, these modifiers appear as *Splinter Sigil* and *Echoing Sigil*.

[How MultiShot changes the projectile count →](docs/architecture.md#modifiers)

### Electric Nova with 8 modifiers

The reel ends with **8 modifiers** on a single Electric Nova. Two copies of **MultiField** turn one target area into three. **Maelstrom** pulls enemies toward the center of each area before the lightning strikes. **Echo** repeats the cast.

[![Electric Nova with eight modifier icons above the three target areas](media/nova.gif)](media/forms.mp4)

[Watch the beam, Ice Nova and modified Electric Nova · 15 sec](media/forms.mp4)

<details>
<summary>How MultiShot and MultiField share one C++ effect</summary>

Both Data Assets use `UEffect_AddProjectiles`. The effect increases `InstanceCount` during stat calculation. For a projectile spell, that means extra projectiles. For a nova, it means extra areas.

```cpp
C.InstanceCount += PerStack * S.Count;
if (C.SpreadAngle < SpreadDeg) C.SpreadAngle = SpreadDeg;
```

The ability builds spawn transforms from these values. During `OnModifySpawns()`, the effect can move projectile origins apart. It skips this lateral offset for abilities tagged `Ability.Nova` to preserve their radial layout.

When modifiers change, `USpellRuntimeData::RecalculateStats()` rebuilds the base stats, groups copies by Gameplay Tag and passes the total count to each effect. Effects run in four phases, `Additive → Multiplicative → Structural → Final`. The spell caches the result for the next cast.

</details>

## Two fireballs, one ability class

Both slots use the same Fireball ability class. I add **MultiShot** to slot 1 and cast from slots **1 → 2 → 1**. The first fireball launches two projectiles, the second launches one, and switching back restores the double shot.

[Watch the two Fireball instances in action · 20 sec](media/slots.mp4)

| | Slot 1 | Slot 2 |
|---|---|---|
| Shared definition | `DA_FireBall` | `DA_FireBall` |
| Runtime state | Instance A with MultiShot | Instance B with no modifiers |
| Result | Two projectiles | One projectile |

I pass the item's `USpellRuntimeData` to the Gameplay Ability System through `FGameplayAbilitySpec::SourceObject`. The spell bar and the granted ability reference the same object. Updating that object changes the next cast without granting the ability again.

<details>
<summary>How the spell bar binds input to an item</summary>

In `USpellBarComponent::GiveAbilityToOwner()`, the slot index becomes the input ID. The last argument supplies the runtime object.

```cpp
FGameplayAbilitySpec Spec(
    SpellData->BaseDefinition->Ability,
    1,
    SlotIndex,
    SpellData
);
AbilitySystemComponent->GiveAbility(Spec);
```

The base ability reads `SourceObject` in `ConvertSpecToData()`. Moving an item preserves its GUID and runtime reference. Replacing the whole spell clears abilities bound to that input ID and grants the replacement.

</details>

<details>
<summary>Cast sequence and effect hooks in USpellBaseAbility</summary>

GAS activation and spell release are separate. A concrete ability can choose when to call `StartCast()`. The base implementation calls these methods in order.

| Method | Responsibility |
|---|---|
| `BeginCast()` | Build a cast context from the origin and cached stats. |
| `RunOnActivate()` | Call `OnActivate()` on active effects. |
| `BuildSpawns()` | Calculate transforms from the count and spread angle. |
| `RunOnModifySpawns()` | Let effects adjust the transforms via `OnModifySpawns()`. |
| `SpawnShapes()` | Call `SpawnOne()` for each transform. |
| `RunOnAfterCast()` | Run `OnAfterCast()`, where Echo schedules the repeat. |
| `FinishCast()` | End the ability unless an Echo is pending. |

**Echo.** A fresh cast resets the repeat depth. To preserve it, `RecastEcho()` saves the previous context, reads the current stats and runs the steps from `RunOnActivate()` through `RunOnAfterCast()` at reduced power. The stack count limits repeats. The ability stays active while `bEchoPending` is set.

**Impact.** A projectile may reach its target after the ability ends. The spawned actor handles `OnBeforeImpact()`, damage application and `OnHit()` for each target.

</details>

## Inventory and drag & drop

I built the mouse interactions in UMG Blueprints. The C++ components handle item transfers, slot rules and spell state.

[Watch two modifiers being equipped · 12 sec](media/drag.mp4)

<details>
<summary>Player components and transfer checks</summary>

![The player character owns the crafting, inventory, spell bar, spell library and inventory manager components](media/player-components.png)

The inventory, crafting panel, spell library and spell bar use `IInventoryContainer`. Before removing an item, `UInventoryManager::Transfer()` checks that the source has it and that the destination accepts it. If insertion fails, the manager tries to return the item to its source.

Modifier compatibility is a separate check. `CanAcceptModifier()` matches the spell's shape tag against `CompatibleShapes`. An empty list accepts any shape.

</details>

## Combat and loot

[![The player launches a fireball at a mage on the castle terrace](media/reel.jpg)](media/duel.mp4)

[Watch the castle fight and item pickups · 23 sec](media/duel.mp4)

After defeating a mage on the terrace, the player picks up a *Haste Sigil* and drags it onto Fireball. Its **Swiftbolt** modifier makes the projectile travel faster in the next fight.

<details>
<summary>Loot selection and save support</summary>

The loot subsystem filters entries by tags and enemy level, then adjusts their weights by rarity. It combines the run seed with the source ID so the selection can be reproduced with the same inputs and entry order.

I implemented inventory, spell library and spell bar persistence through a GameInstance subsystem. The current build has one combat level, so saving is disabled.

</details>

## Source and dependencies

[Source/SpellCrafter](Source/SpellCrafter) contains the Unreal Engine 5.7 C++ project code. The [architecture walkthrough](docs/architecture.md) links directly to the pickup, crafting, spell bar, modifier and casting implementations.

Browse the [abilities](Content/Abilities/PlayerSpells/Spells), [spell recipes](Content/Items/Data/Spells), [modifiers](Content/Items/Data/Modifiers), [UMG widgets](Content/UI/Player/Widgets) and [maps](Content/Levels/Maps).

Compiling requires a UE 5.7 compatible copy of Epic’s GameplayMessageRouter plugin. Place it in `Plugins/GameplayMessageRouter` before generating project files. The tutorial system uses its `GameplayMessageRuntime` module.

Third-party art, sound and animation packs are included in the playable build only. The public project may show missing asset references in the editor. To play the game, download the build at the top of this page.
