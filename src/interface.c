#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include "../include/sharedspice.h"

#define TRACE(var, fmt) (printf(#var": " fmt"\n", var))

int ngexit(int exit_status, NG_BOOL uloading_dll, NG_BOOL error, int id, void *userData){
	printf("Exiting callback called\n");
	return 0;
}

int main(){
	int ret = ngSpice_Init(NULL, NULL, ngexit, NULL, NULL, NULL, NULL);

	if(ret != 0){
		fprintf(stderr, "Couldn't initialize ngspice\n");
		return 1;
	}
	ret = ngSpice_Command("source ./divider.cir");
	
	if(ret != 0){
		fprintf(stderr, "Couldn't load circuit\n");
		return 1;
	}
	
	ret = ngSpice_Command("bg_run");
	if(ret != 0){
		fprintf(stderr, "Couldn't start in the background\n");
		return 1;
	}

	TRACE(ngSpice_running(), "%d");

	ngSpice_Command("quit");
	return 0;
}
