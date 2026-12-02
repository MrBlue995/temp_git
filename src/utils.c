//==============================================================================
//
// Title:		utils.c
// Purpose:		A short description of the implementation.
//
// Created on:	11/04/2023 at 15:08:03 by .
// Copyright:	. All Rights Reserved.
//
//==============================================================================

//==============================================================================
// Include files

#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdio.h>
#include "glob_def.h"

//==============================================================================
// Constants

//==============================================================================
// Types

//==============================================================================
// Static global variables

//==============================================================================
// Static functions

//==============================================================================
// Global variables

//==============================================================================
// Global functions

/*combine s1 and s2 into 1 allocated string and returns it*/
char *join(const char* s1, const char* s2)
{
	char* result = calloc(strlen(s1) + strlen(s2) + 1, 1);
    if (result)
    {
        strcpy(result, s1);
        strcat(result, s2);
    }
	if(s1)
		free(s1);
    return result;
}

void	freeMat(char **mat){
	if (!mat)
		return ;
	
	for (int i = 0; mat[i]; i++);
		free(mat[i]);
	free(mat);
}

int	nameCmp(char *s1, char *s2){
	int i;
	for (i = 0; s1[i]; i++){
		if (s1[i] == '[' || s2[i] == '[')
			break ;
		if (s1[i] != s2[i])
			break ;
	}
	return (s1[i] - s2[i]);
}

int	checkNum(char *num, int type){
	int point = 0;
	char max[22];
	for (int i = 0; num[i]; i++){
		if ((!isdigit(num[i]) && num[i] != '-' && num[i] != '.') || (num[i] == '-' && i != 0) || (num[i] == '.' && type != 2))
			return (1);
		if (num[i] == '.')
			point++;
		if (point > 1)
			return (1);
	}
	if (type == 1 && num[0] == '-')
		return (1);
	return (0);
}

uint8_t	getHexValue(char byte1, char byte2, char *base){
	uint8_t i = 0, j = 0;
	while (base[j] || base[i]){
		if (byte1 != base[i])
			i++;
		if (byte2 != base[j])
			j++;
		if (byte2 == base[j] && byte1 == base[i])
			break ;
	}
	if (i == 16)
		i = 0;
	if (j == 16)
		j = 0;
	return ((i * 16) + j);
}

int count_decimal_places(double num) {
    int count = 0, j, i;
    // Utilizziamo la funzione sprintf per convertire il numero in una stringa
    // e poi contare il numero di cifre dopo il punto decimale.
    char buffer[64] = "";  // buffer di 64 caratteri, più che sufficiente per un double
    sprintf(buffer, "%.20f", num);  // converte il double in una stringa con 20 cifre decimali
	for (i = 0; buffer[i] != '.'; i++)
		;
	i++;
    for (; buffer[i]; i++){
		count++;
		if (buffer[i] == '0'){
			for (j = i; buffer[j]; j++)
				if (buffer[j] != '0')
					break ;
			if (!buffer[j])
				break ;
		}
	}
    return count;
}

void	swapBuffer( unsigned char *buffer, int start, int end ){
	
	unsigned char c;
	
	while (start < end){
		
		c = buffer[start];
		buffer[start] = buffer[end];
		buffer[end] = c;
		start++;
		end--;
	}
}


