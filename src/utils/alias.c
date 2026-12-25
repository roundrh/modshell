#include "alias.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void free_alias(void *value) {
  t_alias *a = (t_alias *)value;
  if (a) {
    free((void *)a->cmd);
    free(a);
  }
}

t_ht_node *insert_alias(t_hashtable *ht, const char *alias, const char *cmd) {
  t_alias *a = malloc(sizeof(*a));
  a->cmd = strdup(cmd);
  return ht_insert(ht, alias, a, free_alias);
}
static void print_alias(const char *key, void *value) {
  t_alias *a = (t_alias *)value;
  if (a && a->cmd) {
    printf("%s='%s'\n", key, a->cmd);
  }
}

void print_aliases(t_hashtable *ht) {
  if (!ht || ht->count == 0) {
    return;
  }
  ht_print(ht, print_alias);
}
