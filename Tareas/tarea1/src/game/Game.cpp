#include "Game.h"

#include <iostream>
#include <fstream>

Game::Game() {
    std::cout << "Construyendo GAME" << std::endl;
}

Game::~Game() {
    std::cout << "Destruyendo GAME" << std::endl;
}

void Game::loadConfig() {
    std::cout << "Cargando configuracion" << std::endl;
    std::string path = "config.txt";
    std::ifstream file (path);
    std::string label;
    while (file >> label) {
        if (label.compare("window") == 0) {
            file >> this->windowWidth >> this->windowHeigth >> this->wR >>
            this->wG >> this->wB;
        }
        if (label.compare("font") == 0) {
            file >> this->direction >> this->fR >> this->fG >> this->fB >> 
            this->sizeFont;
        }
        if (label.compare("entity") == 0) {
            std::unique_ptr<Entity> entity (new Entity());
            file >> entity->label >> entity->directory >> entity->imgWidth >>
            entity->imgHeigth >> entity->pos.x >> entity->pos.y >> 
            entity->imgVel.x >> entity->imgVel.y >> entity->angle;
            entity->srcRect.x = 0;
            entity->srcRect.y = 0;
            entity->srcRect.w = entity->imgWidth;
            entity->srcRect.h = entity->imgHeigth;
            this->entities.push_back((std::move(entity)));
        }  
    } 

    std::cout << "carga finalizada" << std::endl;
}

void Game::init() {
    if (SDL_Init(SDL_INIT_EVERYTHING) != 0) {
        std::cout << "Error al inicializar SDL" << std::endl;
        return;
    }
    if (TTF_Init()<0) {
        std::cout << "Error al inicializar TTF" << std::endl;
        return;
    }
    this->loadConfig();
    
    this->window = SDL_CreateWindow(
        "Tarea 1",
        SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED,
        this->windowWidth,
        this->windowHeigth,
        SDL_WINDOW_SHOWN
    );
    this->renderer = SDL_CreateRenderer(this->window, -1, 0);
    
    this->font = TTF_OpenFont(this->direction.c_str(), this->sizeFont);

    this->isRunning = true;

    for (auto& entity : this->entities) {
        SDL_Surface* imgSurface = IMG_Load(entity->directory.c_str());
        entity->imgTexture = SDL_CreateTextureFromSurface(this->renderer,
         imgSurface);
        SDL_FreeSurface(imgSurface);


        SDL_Surface* txtSurface = TTF_RenderText_Solid(
            this->font,
            entity->label.c_str(),
            {this->fR, this->fG, this->fB}
            );
        entity->txtTexture = SDL_CreateTextureFromSurface(this->renderer,
            txtSurface);
        entity->txtWidth = txtSurface->w;
        entity->txtHeigth = txtSurface->h;
        entity->txtPos.x = 0;
        entity->txtPos.y = 0;
        SDL_FreeSurface(txtSurface);
    }
}

void Game::processInput() {
    SDL_Event sdlEvent;
    while (SDL_PollEvent(&sdlEvent)) {
        switch (sdlEvent.type) {
            case SDL_QUIT:
                this->isRunning = false;
                break;

            case SDL_KEYDOWN:
                if (sdlEvent.key.keysym.sym == SDLK_ESCAPE) {
                    this->isRunning = false;
                }
                if (sdlEvent.key.keysym.sym == SDLK_p) {
                    this->isPaused = !this->isPaused;
                    if (isPaused) {
                        this->pausedTime = SDL_GetTicks(); 
                    } else {
                        this->mPrevFrame += SDL_GetTicks() - this->pausedTime;
                    }
                }
                break;
            break;
            default:
                break;
        }
    }
}

void Game::render() {
    SDL_SetRenderDrawColor(this->renderer, this->wR, this->wG, this->wB, 255);
    SDL_RenderClear(this->renderer);

    for (auto& entity : this->entities) {
        SDL_Rect imgDstRect = {
            static_cast<int>(entity->pos.x),
            static_cast<int>(entity->pos.y),
            static_cast<int>(entity->imgWidth),
            static_cast<int>(entity->imgHeigth)
        };

        SDL_RenderCopyEx(
            this->renderer,
            entity->imgTexture,
            &entity->srcRect,
            &imgDstRect,
            entity->angle,
            NULL,
            SDL_FLIP_NONE
        );


        SDL_Rect txtDstRect = {
            static_cast<int>(entity->pos.x + (entity->imgWidth / 2) - 
            (entity->txtWidth / 2)),
            static_cast<int>(entity->pos.y + (entity->imgHeigth / 2) - 
            (entity->txtHeigth / 2)),
            static_cast<int>(entity->txtWidth),
            static_cast<int>(entity->txtHeigth)
        };

        SDL_RenderCopyEx(
            this->renderer,
            entity->txtTexture,
            NULL,
            &txtDstRect,
            entity->txtAngle,
            NULL,
            SDL_FLIP_NONE
        );
    }
    SDL_RenderPresent(this->renderer);
}

void Game::update() {

    int timeToWait = MILLISECS_PER_FRAME - (SDL_GetTicks() - this->mPrevFrame);
    if (0 < timeToWait && timeToWait <= MILLISECS_PER_FRAME) {
        SDL_Delay(timeToWait);
    }
    double deltaTime = (SDL_GetTicks() - this->mPrevFrame) / 1000.0;

    this->mPrevFrame = SDL_GetTicks();

    
    for (auto& entity : this->entities) {
        entity->pos.x += entity->imgVel.x * deltaTime;
        entity->pos.y += entity->imgVel.y * deltaTime;
        if (entity->pos.x <= 0 || entity->pos.x + entity->imgWidth >= 
        this->windowWidth) {
            entity->imgVel.x = -entity->imgVel.x;
        }
        if (entity->pos.y <= 0 || entity->pos.y + entity->imgHeigth >= 
        this->windowHeigth) {
            entity->imgVel.y = -entity->imgVel.y;
        }
        entity->txtPos.x = entity->pos.x;
        entity->txtPos.y = entity->pos.y;
    }
}


void Game::run() {
    while (this->isRunning) {
        processInput();
        if (!this->isPaused) {
            update();
            render();
        }
    }
    
}

void Game::destroy() {

    SDL_DestroyRenderer(this->renderer);
    SDL_DestroyWindow(this->window);
    
    TTF_Quit();
    SDL_Quit();

}