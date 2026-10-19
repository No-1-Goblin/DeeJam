#include <nds.h>
#include <stdio.h>
#include <gl2d.h>
#include <filesystem.h>
#include "InputHandler.h"
#include "LevelHandler.h"
#include "AudioHandler.h"
#include "GameplayLevel.h"
#include "GameState.h"

// Level count
const int levelCount = 10;

void initSubSprites();

int main(void) {

	// Audio handler
	mm_ds_system sys;
	sys.mod_count 			= 0;
	sys.samp_count			= 0;
	sys.mem_bank			= 0;
	//sys.fifo_channel = FIFO_MAXMOD;
	mmInit( &sys );
	AudioHandler audioHandler;
	audioHandler.init();

	// set video mode
	videoSetMode(MODE_5_3D);
	videoSetModeSub(MODE_5_2D);
 
	// init oam to capture 3D scene
	initSubSprites();
 
	// sub background holds the top image when 3D directed to bottom
	bgInitSub(3, BgType_Bmp16, BgSize_B16_256x256, 0, 0);

	// Initialize GL in 3d mode
	glScreen2D();

	// frame counter to check which screen to render to
	int frame = 0;

	// setup vram banks
	vramSetBankA( VRAM_A_TEXTURE );
	vramSetBankB( VRAM_B_TEXTURE );
	vramSetBankF(VRAM_F_TEX_PALETTE);
	vramSetBankE(VRAM_E_MAIN_SPRITE);

	// nitrofs init
	if (!nitroFSInit(NULL)) {
		consoleDemoInit();
		printf("Failed to init NitroFS");
		while (true)
			swiWaitForVBlank();
	}

	// Set audio track
	audioHandler.setTrack("Mysterious_Forest_Music");
	audioHandler.setPlaying(true);

	InputHandler inputHandler;
    LevelHandler levelHandler;

	GameState gameState;
	// Load the level
    levelHandler.setCurrentLevel(new GameplayLevel(&levelHandler, &gameState));
    levelHandler.getCurrentLevel()->load();
	
	while(pmMainLoop()) {
		// Increment frame counter
		frame++;
		// wait for capture unit to be ready
		while(REG_DISPCAPCNT & DCAP_ENABLE);

		// Update input
		inputHandler.updateKeys();
		if (levelHandler.getCurrentLevel()) {
			levelHandler.getCurrentLevel()->handleInput(inputHandler);
			levelHandler.getCurrentLevel()->update(frame);
			// Alternate rendering every other frame
			// Limits your FPS to 30
			if((frame & 1) == 0)
			{
				lcdMainOnBottom();
				vramSetBankC(VRAM_C_LCD);
				vramSetBankD(VRAM_D_SUB_SPRITE);
				REG_DISPCAPCNT = DCAP_BANK(2) | DCAP_ENABLE | DCAP_SIZE(3);
				// Top screen render code here
				glBegin2D();
				levelHandler.getCurrentLevel()->renderTopScreen();
				glEnd2D();
			}
			else
			{
				lcdMainOnTop();
				vramSetBankD(VRAM_D_LCD);
				vramSetBankC(VRAM_C_SUB_BG);
				REG_DISPCAPCNT = DCAP_BANK(3) | DCAP_ENABLE | DCAP_SIZE(3);
				// Bottom screen render code here
				glBegin2D();
				levelHandler.getCurrentLevel()->renderBottomScreen();
				glEnd2D();
			}
		}
		mmStreamUpdate();
		// Wait for frame update and swap buffers to render
		glFlush(0);
		swiWaitForVBlank();
		levelHandler.handleLevelSwaps();
	}

	return 0;
}


//-------------------------------------------------------
// set up a 2D layer construced of bitmap sprites
// this holds the image when rendering to the top screen
// taken from gl2d dual screen example
//-------------------------------------------------------
void initSubSprites()
{
 
	oamInit(&oamSub, SpriteMapping_Bmp_2D_256, false);
 
	int x = 0;
	int y = 0;
 
	int id = 0;

	//set up a 4x3 grid of 64x64 sprites to cover the screen
	for(y = 0; y < 3; y++)
	for(x = 0; x < 4; x++)
	{
		oamSub.oamMemory[id].attribute[0] = ATTR0_BMP | ATTR0_SQUARE | (64 * y);
		oamSub.oamMemory[id].attribute[1] = ATTR1_SIZE_64 | (64 * x);
		oamSub.oamMemory[id].attribute[2] = ATTR2_ALPHA(1) | (8 * 32 * y) | (8 * x);
		id++;
	}
 
	swiWaitForVBlank();
 
	oamUpdate(&oamSub);
}