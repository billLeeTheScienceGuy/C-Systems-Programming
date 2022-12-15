/**
 * @file csim.c
 * @brief LRU Cache Simulator. Replays Valgrind memory traces to output hits, misses, and evictions.
 * @author Bill Lee
 * @date Fall 2022
 */

#include <getopt.h>
#include <stdlib.h>
#include <unistd.h>
#include <stdio.h>
#include <assert.h>
#include <math.h>
#include <limits.h>
#include <string.h>
#include <errno.h>
#include <stdbool.h>

/* Global Configuration Variables */
int b = 0; /* Number of block (b) bits */
int s = 0; /* Number of set (s) bits */
int E = 0; /* Number of lines per set */

/* Globals derived from command line args */
int B; /* Block size in bytes: B = 2^b */
int S; /* Number of sets: S = 2^s */

/* Global counters to track cache statistics */
int hit_cnt = 0;
int miss_cnt = 0;
int evict_cnt = 0;

/* Global to control trace output */
int verbosity = 0; 
  
/* Typedefs for memory addressing and cache architecture */
typedef unsigned long long int mem_addr_t;

typedef struct cache_line {                    
    char valid;
    mem_addr_t tag;
    int cntr; /* LRU Tracker */
} cache_line_t;

typedef cache_line_t* cache_set_t;
typedef cache_set_t* cache_t;

/* Global Cache Instance */
cache_t cache;  

/**
 * @brief Allocates the data structure for a cache with S sets and E lines per set.
 * Initializes all valid bits, tags, and counters to 0.
 */                    
void init_cache(void) 
{     
    /* Shift logic to evaluate dimensions */
    S = (1 << s);
    B = (1 << b);

    /* Allocate the primary cache array */
    cache = malloc(S * sizeof(cache_set_t));
    if (cache == NULL) {
        fprintf(stderr, "Fatal error: malloc failed in init_cache.\n");
        exit(1);
    }
    
    for (int i = 0; i < S; i++) {
        cache[i] = malloc(E * sizeof(cache_line_t));
        if (cache[i] == NULL) {
            fprintf(stderr, "Fatal error: malloc failed in init_cache.\n");
            exit(1);
        }
        
        for (int j = 0; j < E; j++) {
            cache[i][j].valid = 0;
            cache[i][j].tag = 0;
            cache[i][j].cntr = 0;
        }
    }
}

/**
 * @brief Systemic release of dynamically allocated heap resources.
 */                    
void free_cache(void) 
{
    for (int i = 0; i < S; i++) {
        free(cache[i]);
        cache[i] = NULL;	
    }
    free(cache);
    cache = NULL;
}

/**
 * @brief Simulates a data access at a given memory address in the cache.
 * Evaluates hit, miss, and LRU eviction logic.
 * @param addr The memory address being accessed.
 */                    
void access_data(mem_addr_t addr) 
{
    int cntrLRU = 0;
    mem_addr_t t_bit = (addr >> (s + b));
    mem_addr_t s_bit = (addr >> b) & ((mem_addr_t)(pow(2, s) - 1));

    /* Load the LRU counter by finding the maximum value in the active set */
    for (int i = 0; i < E; i++) {
        if ((cache[s_bit][i].cntr > cntrLRU) && cache[s_bit][i].valid) {
            cntrLRU  = cache[s_bit][i].cntr;
        }	
    }
    
    /* Check for Cache Hit */
    for (int i = 0; i < E; i++) { 
        if (cache[s_bit][i].valid && (cache[s_bit][i].tag == t_bit)) {
            hit_cnt++;
            cache[s_bit][i].cntr = cntrLRU + 1;
            return;
        }
    }
    
    /* Cache Miss */
    miss_cnt++;
    
    for (int i = 0; i < E; i++) {
        /* Cold miss handling */
        if (!cache[s_bit][i].valid) {
            cache[s_bit][i].tag = t_bit;
            cache[s_bit][i].valid = 1;
            cache[s_bit][i].cntr = cntrLRU + 1;
            return;
        }
    }

    /* Cache Eviction Handling */
    int minVal = INT_MAX;
    for (int i = 0; i < E; i++) {
        if (cache[s_bit][i].cntr < minVal && cache[s_bit][i].valid) {
            minVal = cache[s_bit][i].cntr;
        }
    }

    for (int i = 0; i < E; i++) {
        if (cache[s_bit][i].cntr == minVal) {
            cache[s_bit][i].tag = t_bit;
            cache[s_bit][i].valid = 1;
            cache[s_bit][i].cntr = cntrLRU + 1;
            evict_cnt++;
            return;
        }
    }
}
  
/**
 * @brief Parses and replays the given trace file against the simulation architecture.
 * @param trace_fn Path to the trace file.
 */                    
void replay_trace(char* trace_fn) 
{           
    char buf[1000];  
    mem_addr_t addr = 0;
    unsigned int len = 0;
    FILE* trace_fp = fopen(trace_fn, "r"); 

    if (!trace_fp) { 
        fprintf(stderr, "%s: %s\n", trace_fn, strerror(errno));
        exit(1);   
    }

    while (fgets(buf, 1000, trace_fp) != NULL) {
        if (buf[1] == 'S' || buf[1] == 'L' || buf[1] == 'M') {
            sscanf(buf + 3, "%llx,%u", &addr, &len);
      
            if (verbosity) {
                printf("%c %llx,%u ", buf[1], addr, len);
            }

            /* Translate and process memory operations */
            access_data(addr);
            if (buf[1] == 'M') {
                access_data(addr);
            }

            if (verbosity) {
                printf("\n");
            }
        }
    }

    fclose(trace_fp);
}  
  
/**
 * @brief Prints execution usage instructions to standard output.
 * @param argv Command line argument array.
 */                    
void print_usage(char* argv[]) 
{                 
    printf("Usage: %s [-hv] -s <num> -E <num> -b <num> -t <file>\n", argv[0]);
    printf("Options:\n");
    printf("  -h         Print this help message.\n");
    printf("  -v         Optional verbose flag.\n");
    printf("  -s <num>   Number of s bits for set index.\n");
    printf("  -E <num>   Number of lines per set.\n");
    printf("  -b <num>   Number of b bits for block offsets.\n");
    printf("  -t <file>  Trace file.\n");
    printf("\nExamples:\n");
    printf("  linux>  %s -s 4 -E 1 -b 4 -t traces/yi.trace\n", argv[0]);
    printf("  linux>  %s -v -s 8 -E 2 -b 4 -t traces/yi.trace\n", argv[0]);
    exit(0);
}  
  
/**
 * @brief Outputs a summary of the cache simulation statistics to a local result file.
 * @param hits Total cache hits.
 * @param misses Total cache misses.
 * @param evictions Total cache evictions.
 */                    
void print_summary(int hits, int misses, int evictions) 
{                
    printf("hits:%d misses:%d evictions:%d\n", hits, misses, evictions);
    FILE* output_fp = fopen(".csim_results", "w");
    assert(output_fp);
    fprintf(output_fp, "%d %d %d\n", hits, misses, evictions);
    fclose(output_fp);
}  
  
/**
 * @brief Application entry point. Parses CLI arguments, configures the cache, 
 * replays memory accesses, and tracks summary statistics.  
 */                    
int main(int argc, char* argv[]) 
{                      
    char* trace_file = NULL;
    char c;
    
    while ((c = getopt(argc, argv, "s:E:b:t:vh")) != -1) {
        switch (c) {
            case 'b':
                b = atoi(optarg);
                break;
            case 'E':
                E = atoi(optarg);
                break;
            case 'h':
                print_usage(argv);
                exit(0);
            case 's':
                s = atoi(optarg);
                break;
            case 't':
                trace_file = optarg;
                break;
            case 'v':
                verbosity = 1;
                break;
            default:
                print_usage(argv);
                exit(1);
        }
    }

    if (s == 0 || E == 0 || b == 0 || trace_file == NULL) {
        printf("%s: Missing required command line argument\n", argv[0]);
        print_usage(argv);
        exit(1);
    }

    init_cache();
    replay_trace(trace_file);
    free_cache();

    print_summary(hit_cnt, miss_cnt, evict_cnt);
    return 0;   
}