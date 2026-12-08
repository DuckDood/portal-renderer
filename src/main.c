#include <SDL3/SDL_events.h>
#include <SDL3/SDL_surface.h>
#include <stdio.h>
#include <stdlib.h>

#define SDL_MAIN_USE_CALLBACKS
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>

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

SDL_AppResult SDL_AppIterate(void *appstate) {
	struct prog_state *state = appstate;
	
	SDL_Surface *window_surface = SDL_GetWindowSurface(state->window);
	SDL_ClearSurface(window_surface, 0, 0, 0, 255);

	for(int x = 0; x < window_surface->w; ++x) {
		for(int y = 0; y < window_surface->h; ++y) {
			((uint32_t*)window_surface->pixels)[x + (y * window_surface->pitch / sizeof(uint32_t))] = SDL_MapSurfaceRGB(window_surface, y % 255, 0, 0);
		}
	}

	SDL_UpdateWindowSurface(state->window);
	return SDL_APP_CONTINUE;
}
