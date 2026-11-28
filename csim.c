// student id: 2025200717
// please change the above line to your student id

#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <getopt.h>

void printSummary(int hits, int misses, int evictions)
{
  printf("hits:%d misses:%d evictions:%d\n", hits, misses, evictions);
  FILE *output_fp = fopen(".csim_results", "w");
  assert(output_fp);
  fprintf(output_fp, "%d %d %d\n", hits, misses, evictions);
  fclose(output_fp);
}

void printHelp(const char *name)
{
  printf(
      "Usage: %s [-hv] -s <num> -E <num> -b <num> -t <file>\n"
      "Options:\n"
      "  -h         Print this help message.\n"
      "  -v         Optional verbose flag.\n"
      "  -s <num>   Number of set index bits.\n"
      "  -E <num>   Number of lines per set.\n"
      "  -b <num>   Number of block offset bits.\n"
      "  -t <file>  Trace file.\n\n"
      "Examples:\n"
      "  linux>  %s -s 4 -E 1 -b 4 -t traces/yi.trace\n"
      "  linux>  %s -v -s 8 -E 2 -b 4 -t traces/yi.trace\n",
      name, name, name);
}

static int S = 0;
static int E = 0;
static int B = 0;
static int verbose = 0;

static int hits = 0;
static int misses = 0;
static int evictions = 0;
static unsigned long long timestamp = 0;

typedef struct {
  int valid;
  unsigned long long tag;
  unsigned long long lru;
} CacheLine;

static CacheLine *cache = NULL;

static void accessBlock_impl(unsigned long long addr, char op, int s, int size)
{
  int set = (int)((addr >> B) & (unsigned long long)(S - 1));
  unsigned long long tag = addr >> (B + s);
  CacheLine *lines = &cache[(size_t)set * E];

  for (int i = 0; i < E; i++) {
    if (lines[i].valid && lines[i].tag == tag) {
      hits++;
      lines[i].lru = ++timestamp;
      if (verbose) printf(" hit");
      return;
    }
  }

  misses++;
  for (int i = 0; i < E; i++) {
    if (!lines[i].valid) {
      lines[i].valid = 1;
      lines[i].tag = tag;
      lines[i].lru = ++timestamp;
      if (verbose) printf(" miss");
      return;
    }
  }

  evictions++;
  int victim = 0;
  for (int i = 1; i < E; i++)
    if (lines[i].lru < lines[victim].lru)
      victim = i;
  lines[victim].tag = tag;
  lines[victim].lru = ++timestamp;
  if (verbose) printf(" miss eviction");
}

int main(int argc, char *argv[])
{
  int s = 0, b = 0, e = 0;
  char *tracefile = NULL;
  int opt;
  opterr = 0;
  while ((opt = getopt(argc, argv, "hvs:E:b:t:")) != -1) {
    switch (opt) {
      case 'h': printHelp(argv[0]); return 0;
      case 'v': verbose = 1; break;
      case 's': s = atoi(optarg); break;
      case 'E': e = atoi(optarg); break;
      case 'b': b = atoi(optarg); break;
      case 't': tracefile = optarg; break;
      default: printHelp(argv[0]); return 1;
    }
  }
  if (!tracefile || s < 0 || e <= 0 || b < 0) {
    printHelp(argv[0]);
    return 1;
  }

  S = 1 << s;
  E = e;
  B = b;

  cache = calloc((size_t)S * (size_t)E, sizeof(CacheLine));
  assert(cache);

  FILE *fp = fopen(tracefile, "r");
  if (!fp) {
    perror("fopen");
    free(cache);
    return 1;
  }

  char op;
  unsigned long long addr;
  int size, reg;
  while (fscanf(fp, " %c %llx,%d %d", &op, &addr, &size, &reg) == 4) {
    if (verbose) printf("%c %llx,%d", op, addr, size);
    
    accessBlock_impl(addr, op, s, size);
    
    if (verbose) printf("\n");
  }

  fclose(fp);
  free(cache);
  printSummary(hits, misses, evictions);
  return 0;
}