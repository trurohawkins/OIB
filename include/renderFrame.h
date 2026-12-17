#ifndef RENDERFRAME
#define RENDERFRAME
#include <stdint.h>
#include <stdlib.h>
#include <stdatomic.h>
#include <stdio.h>
#include "color.h"

typedef struct {
	int x;
	int y;
} Pos;

#define RENDER_BUFFER_SIZE 256
typedef struct {
	int layer;
	int type;
	int index;
	int cmd;

	Pos pos;
	uint8_t data[RENDER_BUFFER_SIZE];
} RenderCommand;

#define RENDER_COMMAND_MAX 10000
#define MAX_RENDER_LAYERS 16
typedef struct {
	int num;
	RenderCommand queue[RENDER_COMMAND_MAX];
} RenderFrame;

typedef struct {
	void *(*render)(void*);
	void *data;
	int lastRender;
} RenderObject;

#define NUM_FRAMES 3
extern RenderFrame frames[NUM_FRAMES];

extern atomic_int renderWriteIndex;
extern atomic_int renderReadIndex;
extern atomic_int renderActiveIndex;

extern atomic_int newRender;

extern int screenX;
extern int screenY;

void updateScreenSize(int width, int height); 

bool copyRenderData(RenderCommand *reco, void *data, int size);
bool startRendering();
void addRenderCommand(RenderCommand reco);
void sortRenderCommands();
void sendRenderFrame();
void setRenderFD(int fd);

void windowResizeCallback(int sig);

#endif
