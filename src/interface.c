#define _XOPEN_SOURCE 500
#define _POSIX_C_SOURCE 200809L

#define WINDOW_WIDTH  800
#define WINDOW_HEIGHT 600

#define NOB_IMPLEMENTATION
#include "../include/nob.h"

#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <unistd.h>
#include <string.h>
#include <raylib.h>
#include "../include/sharedspice.h"

size_t vec_id    = 0;
size_t time_id   = 0;
double voltage   = 0.00f;
double sim_time  = 0.00f;
bool   btn_state = false;

int ng_getchar(char* outputreturn, int ident, void* userdata){
	NOB_UNUSED(ident);
	NOB_UNUSED(userdata);
	printf("%s\n", outputreturn);

	return 0;
}

int ng_getstat(char* outputreturn, int ident, void* userdata){
	NOB_UNUSED(ident);
	NOB_UNUSED(userdata);
	printf("%s\n", outputreturn);

	return 0;
}

int ng_thread_runs(bool noruns, int ident, void* userdata){
	NOB_UNUSED(ident);
	NOB_UNUSED(userdata);
	if(noruns) printf("background thread stopped\n");
	else printf("background thread started\n");

	return 0;
}

int ng_exit(int exitstatus, bool immediate, bool quitexit, int ident, void* userdata){
	NOB_UNUSED(ident);
	NOB_UNUSED(userdata);
	if(quitexit) {
	  printf("DNote: Returned form quit with exit status %d\n", exitstatus);
	}
	if(immediate) {
	  printf("DNote: Unload ngspice\n");
	  ngSpice_Command("bg_pstop");
	}

	else {
	  printf("DNote: Prepare unloading ngspice\n");
	}

	return exitstatus;
}

// SendData
int ng_data(pvecvaluesall vdata, int numvecs, int ident, void* userdata){
	voltage = vdata->vecsa[vec_id]->creal;
	sim_time = (vdata->vecsa[time_id]->creal) * 1000L; // Time, convert it to ms
	//printf("%.2fV\n", voltage);
	//printf("%.2fms\n", sim_time);
	
	NOB_UNUSED(ident);
	NOB_UNUSED(numvecs);
	NOB_UNUSED(userdata);
	return 0;
}

// InitData
int ng_initdata(pvecinfoall intdata, int ident, void* userdata){
	//printf("---- Vecname == %s -----\n", intdata->vecs[3]->vecname);
	for(int i = 0; i < intdata->veccount; ++i){
		if(strcmp(intdata->vecs[i]->vecname, "out") == 0 ){
			//printf("CAPACITOR OUT FOUND WITH VEC_ID = %d\n", i);
			vec_id = i;
		}else if(strcmp(intdata->vecs[i]->vecname, "time") == 0 ){
			time_id = i;
		}else continue;
	}
	
	NOB_UNUSED(ident);
	NOB_UNUSED(userdata);
	return 0;
}

int get_vsrc_data(double *return_voltage, double actual_time, char *node_name, int id, void *userdata){
	if(btn_state) *return_voltage = 2.5f;
	else *return_voltage = 0.0f;

	NOB_UNUSED(actual_time);
	NOB_UNUSED(node_name);
	NOB_UNUSED(id);
	NOB_UNUSED(userdata);

	return 0;
}

int main(){
	InitWindow(WINDOW_WIDTH, WINDOW_HEIGHT, "Ngspice interface test");
	SetTargetFPS(60);

	//int ret = ngSpice_Init(ng_getchar, ng_getstat, ng_exit, ng_data, ng_initdata, ng_thread_runs, NULL);
	int ret = ngSpice_Init(NULL, ng_getstat, ng_exit, ng_data, ng_initdata, ng_thread_runs, NULL);
	ret = ngSpice_Init_Sync(get_vsrc_data, NULL, NULL, NULL, NULL);

	ret = ngSpice_Command("source ./circuits/rc.cir");
	ret = ngSpice_Command("step 2");
	assert(ret == 0);

	while(!WindowShouldClose()){
		//printf("%.2fms\n", sim_time);
		if(sim_time < 100000){
			ret = ngSpice_Command("step 100");
		}

		if(IsKeyPressed(KEY_SPACE)) btn_state = !btn_state;

		BeginDrawing();
		ClearBackground(BLACK);
		DrawText(TextFormat("%.2fV\n", voltage), WINDOW_WIDTH/2 - MeasureText(TextFormat("%.2fV\n", voltage), 100) / 2, 0, 100, WHITE);
		DrawText(TextFormat("%.2fms\n", sim_time), WINDOW_WIDTH/2 - MeasureText(TextFormat("%.2fms\n", sim_time), 100) / 2, 200, 100, WHITE);

		// Draw the button
		if(!btn_state){
			DrawLine(WINDOW_WIDTH/2-80, 500, WINDOW_WIDTH/2+80, 450, RED);
		}else{
			DrawLine(WINDOW_WIDTH/2-80, 500, WINDOW_WIDTH/2+80, 500, RED);
		}	
		
		EndDrawing();
	}
	

	ret = ngSpice_Command("quit");

	return 0;
}
