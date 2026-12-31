#include "game.hpp"

#ifdef PLATFORM_WEB

Game *Game::webGame_p = nullptr;

#endif

Game::Game() {

    Global::font = LoadFont(JETBRIANS_FONT_PATH);

    SetExitKey(KEY_NULL);
    data.readData(DataMapIndex::DEV_MAP);

    dialog.setCurrentDialog(DialogName::DEBUG_TESTER);

#ifdef PLATFORM_WEB

    webGame_p = this;
#endif
}
 
// I should be revising than doing coding. LOL

Game::~Game() {

#if PLATFORM_WEB

    webGame_p = nullptr;
#endif    
}

#ifdef PLATFORM_WEB

void Game::webLoop() {

    webGame_p->handleUpdating();    
}

#endif

void Game::handleUpdating() {

    nkHandler.update();
    updateGame();

    BeginDrawing();
    {
        ClearBackground(BLACK);

        applyGraphics();


#if ENABLE_RENDERDOC

        if(RendererDebugger::isRenderDocFrameCapturing())
            RendererDebugger::endRenderDocCapture();

#endif
        nkHandler.draw();
    }   
    EndDrawing();
}

void Game::gameLoop() {

#ifdef PLATFORM_WEB

    if(webGame_p)
        emscripten_set_main_loop(webLoop, 0, 1);

#else

    while(!WindowShouldClose()) {

        handleUpdating();
    }

#endif

    CloseWindow();
}

void Game::updateGame() {

    parallexBackground.update(player.getCameraMovement().x);
    world.update(player.getCameraMovement());

    player.update();
    
    button.active = button.getState(UI::Button_State::MOUSE_HOVER);

    button.update(Global::THE_DEBUG_VECTOR);

#ifdef DEBUG_ENABLED

    data.update();

#endif

    dialog.update();

    // world.setpickedTile((TileType) Utils::selectedtileTypeIndex);
    // data.writeData(DataMapIndex::DEV_MAP);
}

void Game::drawGame() {

    world.draw();
    player.draw();
}

void Game::drawUI() {

    // UI::drawBases({Global::THE_DEBUG_RECT.x, Global::THE_DEBUG_RECT.y}, {6, 3});
    button.draw();
    dialog.draw();
}

void Game::applyGraphics() {    

    // Hot-code reload shaders

#ifdef DEBUG_ENABLED

    if(IsKeyPressed(KEY_L)) {

        Terminal::clear();
        Shaders::compileShaders();
    }

    if(IsKeyDown(KEY_H)) {

        Global::hackerMode = !Global::hackerMode;
    }

#endif

    renderer.beginTargetRender();
    {
        ClearBackground(BLACK);
        
    //  DrawTextureV(classicImage, {600, 500}, WHITE);
        particleManager.draw();
    }
    renderer.endTargetRender();
    
    renderer.setCurrentShader((ShaderIndex) Global::shaderIndex);
    renderer.applyShader({player.getObject().x, GetScreenHeight() - player.getObject().y});

    parallexBackground.draw();
    drawGame();
    // particleManager.draw();

    BeginBlendMode(BLEND_ADDITIVE);
    {
        renderer.drawResult();
    }
    EndBlendMode();

    drawUI();

#ifdef DEBUG_ENABLED

    renderer.drawDebugExternal();
#endif
}
