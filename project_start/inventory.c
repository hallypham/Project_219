#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "inventory.h"

/*
Allocates space for the inventory and returns a pointer to it
Space should be allocated for INITIAL_BUCKETS elements in the array.
Sets size to 0 and capacity to INITIAL_BUCKETS

@return a pointer to a new allocated and configured inventory
*/
Inventory *inventory_create(void) {
  // TODO: Phase 1

  Inventory *inv;
  inv = (Inventory *)malloc(sizeof(Inventory));

  inv->buckets = (Item **)calloc(INITIAL_BUCKETS, sizeof(Item *));
  inv->size = 0;
  inv->capacity = INITIAL_BUCKETS;

  return inv;
}

/*
This function performs a simple hash function on the key
and returns the result.

To hash, add the ascii value of each character together

for example, "Hello" would hash with
72 + 101 + 108 + 108 + 111

@param key a pointer to the string to hash
@return the hash digest (sum of all ascii values)
*/
long long unsigned int hash_key(const char *key) {
  // TODO: Phase 1

  long long unsigned int hash_key = 0;
  while (key) {
    hash_key += *key;
    key++;
  }

  return hash_key;
}

/*
This function locates the Item matching the name within
the inventory

If it is not found, NULL is returned. If the item is
present, a pointer to the entry is returned.

In Phase 1, this can simply check the index in the buckets
array.
In Part 2, you may need to navigate a Linked List to locate
the item

@param inv a pointer to the inventory
@param name a pointer to the desired item's name

@return a pointer to the desired item
*/
Item *inventory_find(Inventory *inv, const char *name) {
  // TODO: Phase 1; expand to handle collision chains in Phase 2
  int i = (int)(hash_key(name) % inv->capacity);

  if (inv == NULL || name == NULL || inv->buckets[i] == NULL) {
    return NULL;
  }

  if (strcmp(inv->buckets[i]->name, name) == 0) {
    return inv->buckets[i];
  }

  return NULL; // not found
}

/*
This function returns the current quantity of the desired item.
If the item is not found, 0 is returned.

@param inv A pointer to the inventory
@param name A pointer to the string name of the desired item

@return the integer quantity of the item in the inventory
*/
int inventory_get_quantity(Inventory *inv, const char *name) {
  // TODO: Phase 1

  if (inventory_find(inv, name) == NULL) {
    return 0;
  }

  return inventory_find(inv, name)->quantity;
}

/*
This function adds an item to the hashmap. If the item is already
in the map, it adds the new quantity to the existing quantity.
If the item is not found it:
    1. Allocates space for a new item
    2. Allocates space for the name of the new item
    3. configures the item with the provided values
    4. Sets the Item's next to NULL
    5. Adds 1 to the size
    6. Resizes the hashmap if needed (Size / Capacity >= 0.75)
       This is done before adding a new key.
    7. Adds a pointer to the new item to the hashmap

In Phase 1, you do not need to do step 6.
In Phase 1, step 7 only needs to place the item into the buckets array
In Phase 2, step 6 will need completed, and adding the entry
will require navigating the linked list structure to identify
the proper place to add the pointer.

@param inv A pointer to the inventory
@param name A pointer to the string name of the Item
@param quantity The amount to increase the quantity by
*/
void inventory_add(Inventory *inv, const char *name, int quantity) {
  // TODO: Phase 1; extend for collisions/resizing in Phase 2

  Item *items = malloc(sizeof(Item));
  items = inventory_find(inv, name);

  // Item is already in the map
  if (items != NULL) {
    items->quantity += quantity;
    free(items->name);
    free(items);
    return;
  }

  // 1. + 2.
  Item *new_item = (Item *)malloc(sizeof(Item)); // missing somthg here
  new_item->name = (char *)calloc(strlen(name) + 1, sizeof(char));

  // 3. + 4.
  strcpy(new_item->name, (char *)name);
  new_item->quantity = quantity;
  new_item->next = NULL;

  // 5.
  inv->size += 1;

  // 6.
  if (inv->size <= (inv->capacity * 0.75)) {
    inventory_resize(inv);
  }

  // 7.
  int i = (int)(hash_key(name) % inv->capacity);
  inv->buckets[i]->next = new_item;
  new_item = NULL;
  free(new_item->name);
  free(new_item);
}

/*
This function consumes a quantity of an item from the hash map.
If the item is not found or the quantity available is less
than the quantity requested, 0 is returned.
Otherwise, the quantity is reduced by the given amount.
If the amount is reduced to 0, the item is removed entirely
from the inventory.
1 is returned if the quantity is reduced or the item removed.

@param inv A pointer to the inventory
@param name A pointer to the name of the Item
@param quantity the number to reduce the quantity by

@return 1 if the item's quantity is successfully reduced, 0 otherwise
*/
int inventory_consume(Inventory *inv, const char *name, int quantity) {
  // TODO: Phase 2
  Item *item = malloc(sizeof(Item));
  item = inventory_find(inv, name);

  while (item) {
    if (strcmp(item->name, name) == 0) {
      if (item->quantity < quantity) {
        free(item->name);
        free(item);
        return 0;
      }

      item->quantity -= quantity;
      break;
    }
  }

  // if (quantity == 0) {remove; return 1}
  if (item->quantity == 0) {
    inventory_remove(inv, name);
  }

  free(item->name);
  free(item);
  return 1;
}

/*
This function removes the Item with the given name from the hashmap.
If the item is successfully removed, return 1, otherwise return 0.
Notes:
    1. Be careful to free up any memory related to the Item
    2. If the index you are removing from is chained, move pointers
       such that no items are lost
    3. If you remove the only entry at an index, set the index
       in buckets to NULL

@param inv A pointer to the inventory
@param name A pointer to the name to remove
@return 1 if an item is removed, 0 otherwise
*/
int inventory_remove(Inventory *inv, const char *name) {
  // TODO: Phase 2

  if (inventory_find(inv, name) == NULL) {
    return 0;
  }

  int key = (int)(hash_key(name) % inv->capacity);
  Item *prev = NULL;

  while (inv->buckets[key]) {
    if (strcmp(inv->buckets[key]->name, name) == 0) {
      // If the item is the first
      if (prev == NULL) {
        Item *temp = inv->buckets[key];
        inv->buckets[key] = inv->buckets[key]->next;
        free(temp->name);
        free(temp);
        break;
      }

      // If the item is in the middle or the last of the linked list
      prev->next = inv->buckets[key]->next;
      free(inv->buckets[key]->name);
      free(inv->buckets[key]);
      inv->size--;

      break;
    }
    prev = inv->buckets[key]; // update prev
  }

  free(prev->name);
  free(prev);
  return 1;
}

/*
This function resizes the hashmap when size / capacity >= 0.75
This check is performed in inventory_add before a new key is added
It increases capacity with the following: (capacity * 2) + 1

Notes:
    1. You will need to allocate an entirely buckets array
    2. You will need to iterate through all Items and place
       them in a new location based on their new hash % capacity.
    3. Don't forget to free up the old buckets array

@param inv A pointer to the inventory
*/
void inventory_resize(Inventory *inv) {
  // TODO: Phase 2
  if (inv == NULL) {
    return;
  }

  // 1.
  Item **old_buckets = (Item **)malloc(sizeof(Item *));
  old_buckets = inv->buckets;
  int old_capacity = inv->capacity;
  inv->capacity = old_capacity * 2 + 1;
  inv->buckets = (Item **)calloc(inv->capacity, sizeof(Item *));

  // 2.
  for (int i = 0; i < old_capacity; i++) {
    Item *item = old_buckets[i];
    if (item == NULL) {
      continue;
    }

    item->next = NULL;
    int key = (int)(hash_key(item->name) % inv->capacity);
    Item *new_item = inv->buckets[key];

    while (item) {
      while (new_item->next != NULL) {
        new_item++;
      }
      new_item->next = item;
    }

    free(item);
  }

  // 3.
  free(old_buckets);
}

/*
This function prints the inventory.
If nothing is in the inventory it prints: "Inventory is empty."
Otherwise, it prints every item (In any order) in the format:
"Name: Quantity"
One item per line.

@param inv A pointer to the inventory
*/
void inventory_print(const Inventory *inv) {
  // TODO: Phase 3
  (void)inv;
}

/*
This function completely deletes and frees up all related memory.

@param inv A pointer to the inventory to free up.
*/
void inventory_destroy(Inventory *inv) {
  // TODO: Phase 2
  while (inv) {
    for (int i = 0; i < (int)(inv->capacity); i++) {
      Item *items = inv->buckets[i];
      Item *temp = NULL;
      do {
        items->name = NULL;
        temp = items->next;
        items->next = NULL;
      } while (temp->next != NULL);
      free(inv->buckets[i]);
    }
    free(inv->buckets);
  }
  free(inv);
}
