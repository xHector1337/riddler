#include "helper.h"
#include <stdint.h>
#include <stdlib.h>


#define DEFAULT_START_COUNT 100

unsigned int InitGrowingArray(growingArray* pgrowingArray,size_t typeSize) {
    unsigned int ret = 0;
    if (pgrowingArray == NULL || !typeSize) {
        error("either pGrowingArray is NULL or typeSize is zero.");
        goto end;
    }
    pgrowingArray->indexpointer = 0;
    pgrowingArray->typeSize = typeSize;
    pgrowingArray->pointer = malloc(typeSize * DEFAULT_START_COUNT);
    if (pgrowingArray->pointer == NULL) {
        error("malloc returned NULL");
        goto end;
    }
    pgrowingArray->count = DEFAULT_START_COUNT;
    ret = 1;
    end:
    return ret;
}


unsigned int AddGrowingArray(growingArray* pgrowingArray, void* value) {
    
    unsigned int ret = 0;
    size_t newCountSize = 0;
    size_t newIndexPointer = 0;
    if (pgrowingArray == NULL || pgrowingArray->pointer == NULL || value == NULL) {
        error("Either pgrowingArray or value is NULL");
        goto end;
    }

    if ((newIndexPointer = pgrowingArray->indexpointer +1) >= pgrowingArray->count) {
        newCountSize = pgrowingArray->count * 2;
        void* temp = realloc(pgrowingArray->pointer,newCountSize * pgrowingArray->typeSize);
        if (temp == NULL) {
            error("realloc failed!");
            goto end;
        }

        pgrowingArray->pointer = temp;
        pgrowingArray->count = newCountSize;
    }

    switch (pgrowingArray->typeSize) {
        case 1:
            *((unsigned char*)pgrowingArray->pointer + pgrowingArray->indexpointer) = *(unsigned char*)value;
            break;
        case 2:
            *((uint16_t*)pgrowingArray->pointer + pgrowingArray->indexpointer) = *(uint16_t*)value;
            break;
        case 4:
            *((uint32_t*)pgrowingArray->pointer + pgrowingArray->indexpointer) = *(uint32_t*)value;
            break;
        case 8:
            *((uint64_t*)pgrowingArray->pointer + pgrowingArray->indexpointer) = *(uint64_t*)value;
            break;
        default:
            error("Unknown typeSize of growingArray.");
            goto end;
    }
    pgrowingArray->indexpointer = newIndexPointer;
    ret = 1;
    end:
    return ret;
}

void FreeGrowingArray(growingArray *pgrowingArray) {
    if (pgrowingArray == NULL || pgrowingArray->pointer == NULL) {
        error("pgrowingArray is NULL");
        return;
    }
    pgrowingArray->count = 0;
    pgrowingArray->typeSize = 0;
    pgrowingArray->indexpointer = 0;
    free(pgrowingArray->pointer);
}

unsigned int mystrcmp(char *s1, char *s2) {
    if(s1 == NULL || s2 == NULL) {
        error("either s1 or s2 is NULL.");
        return 0;
    }
    while(1) {
    char c = *(s1++);
    char c1 = *(s2++);
    if (c != c1) {
        return 0;
    }
    if (!c && !c1){
        break;
    }
    }
    return 1;
}

unsigned int mystrncmp(char* s1,char* s2, size_t len) {
    if (s1 == NULL || s2 == NULL) {
        error("either s1 or s2 is NULL.\n");
    }
    for (size_t i = 0; i < len; ++i){
        char c = *(s1++);
        char c1 = *(s2++);
        if (c != c1) {
            return 0;
        }
        if (!c && !c1) {
            break;
        }
    }
    return 1;
}

char* mystrdup(char* s) {
    char* ret = NULL;
    size_t len = 0;
    if (s == NULL) goto end;
    len = mystrlen(s);
    ret = malloc(len+1);
    if (ret == NULL) goto end;
    mystrncpy(ret,s,len);
    ret[len] = 0;
end:
    return ret;    
}

char* mystrstr(char* haystack, char* needle) {
    if(haystack == NULL || needle == NULL) goto end;
    char* p = haystack;
    size_t len = mystrlen(needle);
    while(*p++ && *needle){
        if ((*p == *needle) && (mystrncmp(p,needle,len))) {
            return p;
        }
    }
end:
    return NULL;   
}


char** mystrtok(char* str, char* delim, unsigned int* arraySize) {
    char** ret = NULL;
    size_t len = 0;
    if(str == NULL || delim == NULL){
        error("either str or delim is NULL");
        goto end;
    }

    unsigned int count = 100;
    ret = malloc(count * sizeof(char*));
    if(ret == NULL){
        error("malloc failed for ret");
        goto end;
    }
    char* last = str;
    unsigned int index_counter = 0;
    len = mystrlen(str);
    for(size_t i = 0; delim[i]; ++i){
        for(size_t j = 0; j < len; ++j) {
            if(delim[i] == str[j]) {
                if (index_counter == count) {
                    count *= 2;
                    char** t = realloc(ret,count * sizeof(char*));
                    if (t == NULL){
                        error("realloc failed");
                        goto end;
                    }
                    ret = t;
                }
                str[j] = 0;
                ret[index_counter++] = last;
                last = str + j + 1;
            }
        }
    }

end:
    if(ret && arraySize) {
        *arraySize = index_counter;
    }
return ret;    
}