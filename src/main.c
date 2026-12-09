#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define SDL_MAIN_USE_CALLBACKS
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <SDL3/SDL_events.h>
#include <SDL3/SDL_surface.h>

struct prog_state {
	SDL_Window *window;
};

SDL_AppResult SDL_AppInit(void **appstate, int argc, char **argv) {
	*appstate = calloc(1, sizeof(struct prog_state));
	struct prog_state *state = *appstate;
	if(state == NULL) {
		fprintf(stderr, "Error allocating memory for program state\n");
		goto EXIT;
	}

	state->window = SDL_CreateWindow("renderer", 800, 600, 0);
	if(state->window == NULL) {
		goto EXIT;
	}


	return SDL_APP_CONTINUE;

EXIT:
	return SDL_APP_FAILURE;
}

void SDL_AppQuit(void *appstate, SDL_AppResult result) {
	struct prog_state *state = appstate;
	if(state == NULL) {
		return;
	}

	SDL_DestroyWindow(state->window);

	free(appstate);
}

SDL_AppResult SDL_AppEvent(void *appstate, SDL_Event *event) {
	struct prog_state *state = appstate;
	switch(event->type) {
		case SDL_EVENT_QUIT:
			return SDL_APP_SUCCESS;
			break;
	}

	return SDL_APP_CONTINUE;
}


typedef float vec2 __attribute__ ((vector_size (sizeof(float)*2)));
#define VEC2(x,y) ((vec2){x,y})


typedef struct {
	vec2 begin;
	vec2 end;
	int connection; // -1 for none (regular wall)
} wall;

typedef struct {
	int start; // index in walls array
	int size;
} sector;

wall walls[0];


SDL_AppResult SDL_AppIterate(void *appstate) {
	struct prog_state *state = appstate;
	
	SDL_Surface *window_surface = SDL_GetWindowSurface(state->window);
	SDL_ClearSurface(window_surface, 0, 0, 0, 255);

	const int pitch = window_surface->pitch;
	const int pitch32 = window_surface->pitch / sizeof(uint32_t);
	
	vec2 pos = VEC2(0,0);
	float orientation = SDL_GetTicks() / 1000.;

	for(int x = 0; x < window_surface->w; ++x) {
		int center_pixel = (int)(window_surface->h / 2 * pitch32) + window_surface->w / 2;

		//float pixel_orientation = (float)x / window_surface->w;
		float pixel_orientation = atan2((float)x/window_surface->w - 0.5, 1) + orientation; 
		vec2 pixel_direction = VEC2(cos(pixel_orientation), sin(pixel_orientation));

		vec2 general_direction = VEC2(cos(orientation), sin(orientation));

		((uint32_t*)window_surface->pixels)[center_pixel + (int)(pixel_direction[1] * 200) * pitch32 + (int)(pixel_direction[0] * 200)] = SDL_MapSurfaceRGB(window_surface, 105, 105, 105);
		((uint32_t*)window_surface->pixels)[center_pixel + (int)(general_direction[1] * 200) * pitch32 + (int)(general_direction[0] * 200)] = SDL_MapSurfaceRGB(window_surface, 255, 0, 255);

		
		for(int y = 0; y < window_surface->h; ++y) {
			//((uint32_t*)window_surface->pixels)[x + (y * window_surface->pitch / sizeof(uint32_t))] = SDL_MapSurfaceRGB(window_surface, pixel_direction[0] * 255, pixel_direction[1] * 255, 0);
		}
	}

	SDL_UpdateWindowSurface(state->window);
	return SDL_APP_CONTINUE;
}
