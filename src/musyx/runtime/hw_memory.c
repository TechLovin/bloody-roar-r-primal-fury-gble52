#include "musyx/hardware.h"

void *salMalloc(size_t len) {
  return salHooks.malloc(len);
}

void salFree(void *addr) {
  salHooks.free(addr);
}
