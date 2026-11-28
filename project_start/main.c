#include <stdio.h>
#include <stdlib.h>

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
int main(void) {
  // TODO: Phase 3

  // Create an inventory and print the initial banner
  Inventory *inv = inventory_create();
  printf("Well this is the banner!\n(Because I don't see anything in the "
         "sample output for the banner.)\n");

  // Use getchar() to collect command line at a time
  char ch;
  char *line = (char *)malloc(sizeof(char) * BUFFER_SIZE);
  for (int i = 0; (ch = getchar()) != EOF && i < BUFFER_SIZE; i++) {
    if (ch == '\n') {
      line[i] = '\0';

      // Parse the command lines to the instructor-provided parse_command()
      // And execute each supported command
      Command *cmd;
      if (parse_command(line, cmd) == 1) {
        // Use a switch statement to handle the parsed command type
        switch (cmd->cmd) {}
      }
    }
    line[i] = ch;
  }

  // Free all inventory memory
  inventory_destroy(inv);

  // Printing the goodbye message and exiting
  printf("Goodbye!");
  return 0;
}
