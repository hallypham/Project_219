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
static int is_available(Inventory *inv, const char *target, int available_a,
                        int available_b) {
  // Check if there is any other recipe to get the target
  if (recipe_find(target) == NULL) {
    return 0;
  }

  const Recipe *recipe = recipe_find(target);

  // If any of the ingredient is not available
  while (inventory_get_quantity(inv, recipe->ingredient_a) < recipe->amount_a) {
    if (is_available(inv, recipe->ingredient_a) == 0) {
      return 0;
    }
  }

  if (inventory_get_quantity(inv, recipe->ingredient_b) < recipe->amount_b) {
    if (is_available(inv, recipe->ingredient_b) == 0) {
      return 0;
    }
  }

  return 0;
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
  if (inv == NULL || target == NULL || recipe_find(target) == NULL) {
    return 0;
  }

  // Create a temp inventory
  Inventory *temp = inventory_create();

  for (int i = 0; i < inv->capacity; i++) {
    Item *current = inv->buckets[i];

    while (current != NULL) {
      inventory_add(temp, current->name, current->quantity);
      current = current->next;
    }
  }

  // Check the availability using is_available()
  const Recipe *recipe = recipe_find(target);
  int available_a = recipe->amount_a;
  int available_b = recipe->amount_b;

  // If any of the ingredient is not available
  if (inventory_get_quantity(inv, recipe->ingredient_a)) {
    if (is_available(inv, recipe->ingredient_a, available_a, available_b) ==
        0) {
      return 0;
    }
  }

  if (inventory_get_quantity(inv, recipe->ingredient_b) < recipe->amount_b) {
    if (autocraft_item(inv, recipe->ingredient_b, av) == 0) {
      return 0;
    }
  }

  // Otherwise
  inventory_consume(inv, recipe->ingredient_a, recipe->amount_a);
  inventory_consume(inv, recipe->ingredient_b, recipe->amount_b);
  inventory_add(inv, recipe->result, 1);
  return 1;
}
