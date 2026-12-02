/*
 ============================================================================
 Name        : 004Data.c
 Author      : 
 Version     :
 Copyright   : Your copyright notice
 Description : Hello World in C, Ansi-style
 ============================================================================
 */

#include <stdio.h>
#include <stdlib.h>


long long int g_data=0xFFFFAAABBC123445;


int main(void) {


	char *pAdress=(char*)&g_data;
	printf("%p",pAdress);






}
