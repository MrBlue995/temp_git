#ifndef _TYPES_H
#define _TYPES_H

#define MAX_STR_LEN 512
#define MAX_FUN_NAME_LEN 100

#pragma pack(1)

typedef unsigned char uint8_t;

typedef struct 
{
    char msg[20];
    int validity;
} T_prova;

typedef struct 
{
    char field1;
    int field2;
    float field3;
} T_str;

#endif