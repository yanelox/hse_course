#include "data.h"
#include <stdlib.h>

struct data make_data () {
  struct data ret = {NULL, 0};
  ret.word = malloc (max_capacity);

  return ret;
}
