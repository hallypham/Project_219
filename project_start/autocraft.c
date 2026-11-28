#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "autocraft.h"
#include "crafting.h"
#include "inventory.h"
#include "recipes.h"

/*
This function checks the availability of the ingredients.

@param inv A pointer to the inventory
@param target A pointer to the name of the desired final product
@return int 0 if unavailable; 1 if available
*/
static int is_available(Inventory *temp, const char *target, int needed) {
  // Check if it's available already or not
  if (inventory_get_quantity(temp, target) >= needed) {
    return 1;
  }

  // Check if there is any other recipe to get the target
  if (recipe_find(target) == NULL) {
    return 0;
  }

  const Recipe *recipe = recipe_find(target);
  if (recipe == NULL) {
    return 0;
  }

  // Check if the target is available
  while (inventory_get_quantity(temp, target) < needed) {
    // If any of the ingredients is not available
    if (!is_available(temp, recipe->ingredient_a, recipe->amount_a)) {
      return 0;
    }
    if (!is_available(temp, recipe->ingredient_b, recipe->amount_b)) {
      return 0;
    }

    // If both the ingredients are available
    inventory_consume(temp, recipe->ingredient_a, recipe->amount_a);
    inventory_consume(temp, recipe->ingredient_b, recipe->amount_b);

    inventory_add(temp, recipe->result, 1);
  }

  return 1;
}

/*
This function crafts a target by crafting all required materials first.
If this is not possible, no changes are made to the inventory and
0 is returned
If the full auto-crafting operation is possible, the crafting is handled
and 1 is returned.

@param inv A pointer to the inventory
@param target A pointer to the name of the desired final product
*/
int autocraft_item(Inventory *inv, const char *target) {
  // Optional extra credit. Leave this stub unchanged if not attempting it.

  // Check if the parameters are NULL and if there is any other recipe to get
  // the target
  if (inv == NULL || target == NULL) {
    return 0;
  }

  // Check the availability using is_available()
  const Recipe *recipe = recipe_find(target);
  if (recipe == NULL) {
    return 0;
  }

  // Create a temp inventory
  Inventory *temp = inventory_create();
  if (temp == NULL) {
    return 0;
  }

  // Copy all the items from inv to temp
  for (int i = 0; i < (int)(inv->capacity); i++) {
    Item *current = inv->buckets[i];

    while (current != NULL) {
      inventory_add(temp, current->name, current->quantity);
      current = current->next;
    }
  }

  // If not available, destroy temp
  if (!is_available(temp, recipe->ingredient_a, recipe->amount_a) ||
      !is_available(temp, recipe->ingredient_b, recipe->amount_b)) {
    inventory_destroy(temp);
    return 0;
  }

  // If available, craft
  inventory_consume(temp, recipe->ingredient_a, recipe->amount_a);
  inventory_consume(temp, recipe->ingredient_b, recipe->amount_b);

  inventory_add(temp, recipe->result, 1);

  // Clear the inv
  for (int i = 0; i < (int)(inv->capacity); i++) {
    Item *current = inv->buckets[i];

    while (current != NULL) {
      Item *next = current->next;

      free(current->name);
      free(current);
      current = next;
    }
  }

  free(inv->buckets);

  // Replace inv by temp
  *inv = *temp;
  free(temp);

  return 1;
}
