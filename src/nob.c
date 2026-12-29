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

void append_raylib_ldflags(Nob_Cmd *cmd){
	nob_cmd_append(cmd, "-lraylib");
	nob_cmd_append(cmd, "-lX11");
	nob_cmd_append(cmd, "-lGL");
	nob_cmd_append(cmd, "-lm");
}

void append_ldflags(Nob_Cmd *cmd){
	nob_cmd_append(cmd, "-Wl,-rpath=$ORIGIN/../libs/linux/");
	nob_cmd_append(cmd, "-L../libs/linux/");
	nob_cmd_append(cmd, "-lngspice");
	nob_cmd_append(cmd, "-lpthread");
}

void build_interface(Nob_Cmd *cmd){
	nob_cmd_append(cmd, "cc");
	append_cflags(cmd);
	nob_cmd_append(cmd, "-o");
	nob_cmd_append(cmd, "interface");
	nob_cmd_append(cmd, "interface.c");
	append_ldflags(cmd);
	append_raylib_ldflags(cmd);
}

void build_example(Nob_Cmd *cmd){
	nob_cmd_append(cmd, "cc");
	append_cflags(cmd);
	nob_cmd_append(cmd, "-o");
	nob_cmd_append(cmd, "example");
	nob_cmd_append(cmd, "example.c");
	append_ldflags(cmd);
}

int main(int argc, char **argv){
	NOB_GO_REBUILD_URSELF(argc, argv);
	bool interface = false;
	bool example   = false;
	
	while(argc > 1){
		shift_args(&argc, &argv);

		if(strcmp(argv[0], "interface") == 0) interface = true;
		else if(strcmp(argv[0], "example") == 0) example = true;
		else continue;
	}
	
	Nob_Cmd cmd = {0};

	if(interface) build_interface(&cmd);
	if(example) build_example(&cmd);
	if(!interface && !example){ 
		nob_log(NOB_ERROR, "Nothing to build");
		return 1;
	}

	if(!nob_cmd_run(&cmd)) return 1;


	return 0;
}
