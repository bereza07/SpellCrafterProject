# How spell crafting works in SpellCrafter

[← Project overview](../README.md) · **English** · [Русский](architecture.ru.md)

**C++** · [Pickup](../Source/SpellCrafter/Core/Items/LootPickup.cpp) · [Crafting](../Source/SpellCrafter/Core/Player/Components/Craft/SpellCrafterComponent.cpp) · [Spell bar and GAS](../Source/SpellCrafter/Core/Player/Components/SpellBar/SpellBarComponent.cpp) · [Modifiers](../Source/SpellCrafter/Core/Player/Abilities/Spell/RuntimeSpellStatsInfo/SpellRuntimeData.cpp) · [Casting](../Source/SpellCrafter/Core/Player/Abilities/Spell/Ability/SpellBase/SpellBaseAbility.cpp)

The player picks up a **Projectile** shape, a **Fire** element and a **Splinter Sigil**. They combine the shape and element to craft Fireball, equip it, then drag the sigil onto it. The next press of the same key launches two projectiles.

The left side of the diagram shows how the player creates spell **A**. The right side shows how the sigil targets that spell on the bar. **A** is the same item ID on both paths.

<p align="center">
  <img src="../media/item-flow.png" width="700" alt="Crafting creates Fireball with item ID A. Equipping the sigil passes that same ID as SpellID.">
</p>

[Pickup, crafting and first cast · 15 sec](../media/craft.mp4) · [Equipping MultiShot and Echo · 12 sec](../media/drag.mp4)

## 1. Picking up an item

When the character reaches a pickup, `ALootPickup` checks the item type. Shapes, elements and sigils go to `UInventoryComponent`. Ready-made spells go to `USpellLibraryComponent`.

Each pickup carries an `FItemInstance`. Its `Data` field identifies the kind of item. Its `ItemId` identifies the particular copy the player picked up. That lets the player drag one specific sigil out of a collection of identical ones.

<details>
<summary>Why I split the inventory, crafter and spell bar into components</summary>

Each component has its own rules. The inventory stores items, the crafter checks shapes and elements, and the bar grants abilities. Putting all those rules on the character would mean editing the character class even for a change to one crafting slot.

I put the rules in components and gave them a shared `IInventoryContainer` interface. `UInventoryManager::Transfer()` can ask any destination whether it accepts an item. The same method moves a shape from the inventory into the crafter and a finished spell from the crafter onto the bar.

If insertion fails after the initial check, the manager tries to return the item to its source. In the inventory it may land in a different free slot.

</details>

## 2. Turning a shape and an element into Fireball

The player drags **Projectile** into the shape slot and **Fire** into the element slot. UMG widgets handle the drag. Before removing the item from the inventory, `Transfer()` asks the crafter whether the item fits and the slot is free. Dropping an element into the shape slot leaves it in the inventory.

When the player clicks Craft, `CraftSpell()` passes the shape and element to `USpellLibraryDataAsset::FindSpell()`. It looks for a recipe with that pair of references. If the lookup fails, both ingredients stay in place.

For **Projectile + Fire**, the lookup returns a reference to `DA_FireBall`. I then give the new item its own ID and create an object to hold its modifiers and stats.

```cpp
Result.ItemId = FGuid::NewGuid();
Result.Data = Def;
Result.RuntimeData = NewObject<USpellRuntimeData>(this);
Result.RuntimeData->InitializeFromDefinition(Def);
```

The crafter stores the item in `ResultSpell` and clears both input slots. The player can drag the fireball straight onto the bar.

<details>
<summary>Composition. How different spells share the same parts</summary>

I configure each recipe in the editor by referencing a shape and an element. These three recipes use just two shapes and two elements.

- `DA_FireBall` pairs `DA_Projectile` with `DA_Fire`.
- `DA_IceBall` reuses that projectile with `DA_Ice`.
- `DA_FireNova` keeps the fire element and switches the shape to `DA_Nova`.

If I change the base speed in `DA_Projectile`, both fire and ice projectiles pick up the change the next time their stats are calculated. Nova uses a different shape, so its stats stay the same. This saves me from copying projectile settings into every recipe.

</details>

## 3. Binding a spell to a key

Fireball keeps its item ID A when the player moves it to the bar. `USpellBarComponent` stores the item in the selected slot and grants an ability through the Gameplay Ability System (GAS).

In `GiveAbilityToOwner()`, two arguments connect input to the spell. `SlotIndex` becomes the slot's `InputID`. `SpellData` points to the runtime data for Fireball A.

```cpp
FGameplayAbilitySpec Spec(
    SpellData->BaseDefinition->Ability,
    1,
    SlotIndex,
    SpellData
);
AbilitySystemComponent->GiveAbility(Spec);
```

`FGameplayAbilitySpec` stores that last argument in `SourceObject`. The ability retrieves it through `ConvertSpecToData()`. The bar and ability now refer to the same object, so adding a sigil requires no new ability grant.

<a name="modifiers"></a>

## 4. What changes when the player equips MultiShot?

This is the right side of the first diagram. The player drops **Splinter Sigil** onto Fireball. The sigil has its own ID. The `SpellID` argument in `AddModifier(Modifier, SpellID)` tells the bar **which spell to change**.

1. The `W_SpellModifiers` widget passes the sigil and ID A through `ISpellEditable`. The bar finds the item where `ItemId == SpellID`.
2. `CanAcceptModifier()` checks whether the sigil fits the spell's shape. An empty `CompatibleShapes` list accepts any shape. Otherwise the list must match the shape's tag.
3. On success, `AddModifier()` appends the sigil to `Modifiers` and calls `RecalculateStats()`. The bar announces the change through `OnSpellSlotChanged`.

**Where does the extra projectile come from?** Fireball starts with one projectile. One MultiShot sigil adds another. The spell recalculates its stats when the loadout changes, so the next cast reads `InstanceCount = 2` from `Cached`.

<details>
<summary>How do identical sigils stack, and what happens when the player removes one?</summary>

`RecalculateStats()` starts from the base stats of the shape and element. It then groups equipped sigils by Gameplay Tag. For two identical sigils the effect receives `S.Count = 2`. Each sigil keeps its own `ItemId`.

Effects modify stats in the order `Additive → Multiplicative → Structural → Final`. During the `Structural` phase, `UEffect_AddProjectiles` increases the number of objects to spawn.

```cpp
C.InstanceCount += PerStack * S.Count;
```

MultiField uses the same code. Two of the eight modifiers in the [Electric Nova clip](../media/forms.mp4) are MultiField sigils. Each adds one area to the original, giving the three circles visible on the ground.

When the player removes a sigil, `RemoveModifierById()` finds it by ID and recalculates from the remaining set. That saves me from writing a separate undo formula for each effect.

</details>

<details>
<summary>How the UI knows which slot changed</summary>

I use Event Dispatchers for UI updates. In C++ these are multicast delegates marked `BlueprintAssignable`. Each widget subscribes to the component whose data it displays.

- **Inventory.** When an item is added or removed, `UInventoryComponent` sends the item ID and change type to `W_InventoryPanel` through `OnItemSlotChanged`.
- **Spell bar.** After a successful edit, `USpellBarComponent` calls `OnSpellSlotChanged.Broadcast(Pair.Key, Pair.Value)`. Both `W_SpellPanel` and `W_ModifierPanel` receive the slot index and updated item.

The widgets get the data when it changes, so they can skip polling every slot in `Tick()`.

</details>

## 5. Why two fireballs can fire different volleys

The player equips another Fireball in the next slot. The first now has two MultiShot sigils and the second has one.

I use the **Flyweight** principle here. Both items reference the same `DA_FireBall` asset. It holds references to the shape, element, ability class, visual effects and sounds. Crafting another fireball reuses those references without copying the definition.

Each fireball has its own `USpellRuntimeData` for equipped sigils (`Modifiers`), active effects (`ActiveEffects`) and calculated stats (`Cached`). Each slot's ability gets its own runtime object through `SourceObject`.

<p align="center">
  <img src="../media/spell-instances.png" width="700" alt="Two slots share DA_FireBall. Each ability spec points to its own spell's runtime data.">
</p>

**Multishot in the diagram counts equipped sigils.** Each fireball starts with one projectile and gains one per sigil.

| Slot | MultiShot sigils | Projectiles per cast |
|---|---|---|
| A | 2 | 1 + 2 = **3** |
| B | 1 | 1 + 1 = **2** |

Remove one sigil from A and both slots now fire two projectiles. Only A needs to recalculate.

The [two-slot video](../media/slots.mp4) tests the same idea with a simpler loadout. A has one sigil and B has none. I press **1 → 2 → 1** and get **2 → 1 → 2** projectiles.

## 6. Why Echo repeats the whole volley

MultiShot determines how many projectiles appear in one volley. Echo starts a timer after the shot. When the timer fires, the ability builds the spawn positions again using the spell's current stats.

![A single projectile, a double shot and a double shot with a delayed repeat](../media/comparison.gif)

The right panel shows one MultiShot sigil and one Echo sigil. Two projectiles launch immediately, followed by two more at 40% power. Each repeat increments `EchoDepth`. One Echo sigil allows one repeat, which stops the spell from repeating indefinitely.

<details>
<summary>Template Method. What do a projectile and a nova have in common?</summary>

`USpellBaseAbility::StartCast_Implementation()` defines the default cast sequence. A projectile starts in front of the caster, while a nova targets an area on the ground. A specific ability can override `GetSpellOrigin()` and `BuildSpawnTransforms()` in C++ or Blueprint and keep the rest of the sequence.

This lets me change the placement of projectiles or areas without duplicating effect calls and ability cleanup. The base implementation runs these steps in order.

| Method | What it does |
|---|---|
| `BeginCast()` | Gets the origin and copies the calculated stats into the cast context. |
| `RunOnActivate()` | Calls `OnActivate()` on active effects. |
| `BuildSpawns()` | Calculates projectile positions and directions. |
| `RunOnModifySpawns()` | Lets effects adjust positions. This is where MultiShot moves the origins apart. |
| `SpawnShapes()` | Spawns one actor at each calculated transform. |
| `RunOnAfterCast()` | Calls `OnAfterCast()`. Echo schedules the repeat here. |
| `FinishCast()` | Ends the ability unless a repeat is pending. |

`RecastEcho()` preserves the repeat depth and reruns the steps from `RunOnActivate()` through `RunOnAfterCast()`. Calling the usual `BeginCast()` would reset the counter.

</details>

<details>
<summary>How can MultiShot and Echo work together without a class for every combination?</summary>

I use **effect composition**. All effects share the `USpellEffect` base class. `UEffect_AddProjectiles` adjusts projectile count and placement, while `UEffect_Echo` reacts after a volley. Each works on its own or alongside the other.

Equipping both effects gives me a repeating double shot without a new subclass. The timing matters. MultiShot changes the projectile count before the ability builds the spawn positions. Echo schedules the repeat after the volley.

</details>

### What happens on impact?

By the time a projectile hits, the ability may have ended. The projectile handles the impact itself. At spawn it receives its damage value and a reference to the spell data. `ABaseSpawnableShape::HandleImpact()` calls `OnBeforeImpact()` once for the contact. It then applies damage and additional effects to each target and calls `OnHit()`.

[← Project overview](../README.md) · [Русская версия](architecture.ru.md)
