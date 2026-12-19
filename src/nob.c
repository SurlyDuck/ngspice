#define NOB_IMPLEMENTATION
#include "../include/nob.h"

// From my make file
//CFLAGS= -ggdb -I../include/ -std=c99 -Wall -Wextra -pedantic
//LDFLAGS=  -Wl,-rpath='$$ORIGIN/../libs/linux/' -L../libs/linux/ -lngspice 
//
//all: interface
//
//interface: interface.c
//	$(CC) $(CFLAGS) -o interface interface.c $(LDFLAGS)


void append_cflags(Nob_Cmd *cmd){
	nob_cmd_append(cmd, "-ggdb");
	nob_cmd_append(cmd, "-I../include/");
	nob_cmd_append(cmd, "-std=c99");
	nob_cmd_append(cmd, "-Wall");
	nob_cmd_append(cmd, "-Wextra");
	nob_cmd_append(cmd, "-pedantic");
}

void append_ldflags(Nob_Cmd *cmd){
	nob_cmd_append(cmd, "-Wl,-rpath=$ORIGIN/../libs/linux/");
	nob_cmd_append(cmd, "-L../libs/linux/");
	nob_cmd_append(cmd, "-lngspice");
}

int main(int argc, char **argv){
	NOB_GO_REBUILD_URSELF(argc, argv);
	

	Nob_Cmd cmd = {0};
	nob_cmd_append(&cmd, "cc");
	append_cflags(&cmd);
	nob_cmd_append(&cmd, "-o");
	nob_cmd_append(&cmd, "interface");
	nob_cmd_append(&cmd, "interface.c");
	append_ldflags(&cmd);

	if(!nob_cmd_run(&cmd)) return 1;

	if(argc > 1){
		nob_shift_args(&argc, &argv);
		if(strcmp(argv[0], "run") == 0){
			nob_cmd_append(&cmd, "./interface");
			if(!nob_cmd_run(&cmd)) return 1;
		}
	}


	return 0;
}
