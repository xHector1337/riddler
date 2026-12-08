#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

//#define DEBUG

#ifdef DEBUG
#define error(x) printf("[%s] failed with error: %s\n",__func__,x)
#else
#define error(x)
#endif

typedef struct{
    size_t typeSize;
    size_t count;
    size_t indexpointer;
    void* pointer;
}growingArray;

unsigned int InitGrowingArray(growingArray* pgrowingArray,size_t typeSize);
unsigned int AddGrowingArray(growingArray* pgrowingArray, void* value);
void FreeGrowingArray(growingArray* pgrowingArray);

unsigned int mystrcmp(char* s1, char* s2);
char* mystrdup(char* s);
char* mystrstr(char* haystack, char* needle);
char** mystrtok(char* str, char* delim, unsigned int* arraySize);
extern size_t mystrlen(char* s);
extern size_t mystrncpy(char* dest, char* src, size_t size);