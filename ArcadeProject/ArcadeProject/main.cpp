#include <sgg/graphics.h>
#include "util.h"
#include "gamestate.h"



static void draw()
{
	GameState::getInstance()->draw();
}

static void update(float dt)
{
	GameState::getInstance()->update(dt);
}

static void init()
{
	GameState::getInstance()->init();
}

int main(int argc, char** argv) {
	graphics::createWindow(1600, 900, "Forsaken Blight"); //dhmiourgia window me diastaseis kai onoma
	init();
	graphics::setDrawFunction(draw);
	graphics::setUpdateFunction(update);
	graphics::setCanvasSize(GameState::getInstance()->getCanvasWidth(), GameState::getInstance()->getCanvasHeight());
	graphics::setCanvasScaleMode(graphics::CANVAS_SCALE_FIT);
	graphics::startMessageLoop();
	return 0;
};