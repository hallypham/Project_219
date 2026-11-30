#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "autocraft.h"
#include "crafting.h"
#include "inventory.h"
#include "parser.h"
#include "recipes.h"

/*
PHASE 3 - THE CRAFTING TABLE

Complete the command-line application.

- Create an inventory and print the initial banner.
- Use getchar() to collect one complete command line at a time.
- Pass command lines to the instructor-provided parse_command().
- Execute each supported command, including the required output messages.
- Use a switch statement to handle the parsed command type.
- Continue until a quit command or EOF; support an EOF without a final newline.
- Free all inventory memory before printing the goodbye message and exiting.

The optional autocraft command can call autocraft_item() without any
special compilation flags. Its default stub returns 0 until the
extra-credit functionality has been implemented.

You may design your own additional functions to organize this program.
*/
int main() {
  // TODO: Phase 3

  // Create an inventory and print the initial banner
  Inventory *inv = inventory_create();
  /* printf("Hellooooooooooooooo\n"); */ // mismatch the output :(

  // Use getchar() to collect command line at a time
  char ch;
  char *line = (char *)malloc(sizeof(char) * BUFFER_SIZE);
  Command *cmd = (Command *)malloc(sizeof(Command));

  for (int i = 0; i < BUFFER_SIZE; i++) {
    ch = getchar();
    if (ch == '\n' || ch == EOF) {
      line[i] = '\0';

      // Parse the command lines to the instructor-provided parse_command()
      // And execute each supported command
      if (parse_command(line, cmd) == 1) {
        // Use a switch statement to handle the parsed command type
        switch (cmd->cmd) {
        case CMD_GATHER:
          inventory_add(inv, cmd->item, cmd->quantity);
          break;
        case CMD_USE:
          if (!inventory_consume(inv, cmd->item, cmd->quantity)) {
            printf("Cannot use %s:\n", cmd->item);
          }
          break;
        case CMD_FIND:
          if (inventory_find(inv, cmd->item) != NULL) {
            printf("%s: %d\n", cmd->item,
                   inventory_get_quantity(inv, cmd->item));
          } else {
            printf("%s: 0\n", cmd->item);
          }
          break;
        case CMD_INVENTORY:
          inventory_print(inv);
          break;
        case CMD_DISCARD:
          if (inventory_remove(inv, cmd->item) == 1)
            printf("Discarded %s.\n", cmd->item);
          else
            printf("Cannot discard %s:\n", cmd->item);
          break;
        case CMD_CRAFT:
          if (craft_item(inv, cmd->item) == 1)
            printf("Crafted %s!\n", cmd->item);
          else if (!recipe_find(cmd->item)) {
            printf("Unknown recipe: %s.\n", cmd->item);
          } else
            printf("Cannot craft %s:\n", cmd->item);
          break;
        case CMD_STATS:
          printf("Distinct entries: %d | Buckets: %d\n", inv->size,
                 inv->capacity);
          break;
        case CMD_QUIT:
          // Free all the memory
          free(line);
          free(cmd);
          inventory_destroy(inv);
          printf("Goodbye, adventurer!\n");
          return 0;
          break;
        case CMD_AUTOCRAFT:
          if (autocraft_item(inv, cmd->item) == 1)
            printf("Successfully crafted %s!\n", cmd->item);
          else
            printf("Cannot autocraft %s:\n", cmd->item);
          break;
        default:
          printf("Invalid command.\n");
          break;
        }
      } else // if parse_command() == 0
        printf("Invalid command.\n");
      if (ch == EOF) {
        // Free all the memory
        free(line);
        free(cmd);
        inventory_destroy(inv);
        printf("Goodbye, adventurer!\n");
        return 0;
      }
      i = -1;
    } else // if ch != '\n'
      line[i] = ch;
    // Continue until a quit command or EOF; support an EOF without a final
    // newline.
  }

  // Free all the memory
  free(line);
  free(cmd);
  inventory_destroy(inv);

  // Printing the goodbye message and exiting
  printf("Goodbye, adventurer!");
  return 0;
}
