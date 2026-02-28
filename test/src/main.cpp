#include <iostream>

#include <glm/glm.hpp>
#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>
#include <sol/sol.hpp>

using namespace std;

/*
Creo que sería necesario actualizar el ControlManager para que incluya una
función ControllerButtonDown o algo así. Posiblemente también sea necesario
actualizar las acciones para que sean P1_UP, P1_DOWN, P2_LEFT, P2_JUMP, etc.
y mapear los botones del control a las que sean P2 y las teclas a P1. Ahí me
dice se tiene alguna otra idea.


También se podrían usar 2 controles, pero tal vez se complique un poco más.
*/


int main(int argc, char** argv) {
	SDL_Init(SDL_INIT_EVERYTHING);
	cout << "SDL Initialized" << endl;

	// SDL_NumJoysticks() devuelve el número de joysticks conectados.
	cout << SDL_NumJoysticks() << " joysticks found" << endl;

	// SDL_GameControllerOpen(0) abre el control en la posición 0.
	// Si no hay control en esa posición, devuelve NULL y setea un error.
	vector<SDL_GameController*> controllers;

    for (int i = 0; i < SDL_NumJoysticks(); ++i) {
        if (SDL_IsGameController(i)) {
            SDL_GameController* controller = SDL_GameControllerOpen(i);
            if (controller) {
                controllers.push_back(controller);
                cout << "Controller " << i << " connected" << endl;
            } else {
                cerr << "Failed to open controller " << i << ": " << SDL_GetError() << endl;
            }
        }
    }

	SDL_Event event;
	bool running = true;

	SDL_Window* window = SDL_CreateWindow( "Motor de juegos 2D",
		SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
		800, 600,
		SDL_WINDOW_SHOWN
	);

	while (running) {
		while (SDL_PollEvent(&event)) {
			switch ( event.type ) {
				case SDL_QUIT:
					running = false;
					break;


				case SDL_CONTROLLERBUTTONDOWN:{
					// códigos de botón
					// según entendí GameController es una extensión de Joystick
					// que funciona como un tipo de abstracción.
					// Si se usa un control que no sea de Xbox, los botones
					// se mapean a los a los equivalentes.
					cout << "Button " << (int)event.cbutton.button
                         << " pressed on controller " << event.cbutton.which << endl;
                    if (event.cbutton.button == SDL_CONTROLLER_BUTTON_X)
                        cout << "Controller " << event.cbutton.which 
						<< ": X button pressed" << endl;
                    break;
				}

				case SDL_CONTROLLERBUTTONUP:{

                    break;
				}

				// 24000 para zona muerta.
				// 32767 para el máximo.
				case SDL_CONTROLLERAXISMOTION:{
                    if (event.caxis.value < -24000 || event.caxis.value > 24000) {
                        cout << "Axis " << (int)event.caxis.axis
                             << " moved to " << (int)event.caxis.value
                             << " on controller " << event.caxis.which << endl;
                    }
                    break;
				}
				//Hay que estar revisando si hay un control conectado para poder
				//abrirlo y cerrarlo en caso de que se conecte o desconecte
				case SDL_CONTROLLERDEVICEADDED:{
					int newControllerIndex = event.cdevice.which;
                    if (SDL_IsGameController(newControllerIndex)) {
                        SDL_GameController* newController = SDL_GameControllerOpen(newControllerIndex);
                        if (newController) {
                            controllers.push_back(newController);
                            cout << "Controller " << newControllerIndex << " added" << endl;
                        }
                    }
                    break;
				}

				case SDL_CONTROLLERDEVICEREMOVED:{
					int removedControllerId = event.cdevice.which;
                    for (auto it = controllers.begin(); it != controllers.end(); ++it) {
                        if (SDL_JoystickInstanceID(SDL_GameControllerGetJoystick(*it)) == removedControllerId) {
                            SDL_GameControllerClose(*it);
                            controllers.erase(it);
                            cout << "Controller " << removedControllerId << " removed" << endl;
                            break;
                        }
                    }
                    break;
				}

				case SDL_KEYDOWN:{
					if (event.key.keysym.sym == SDLK_ESCAPE) {
						running = false;
					}						
					break;
				}

				default:
					break;
			}
		}
	}
	
	 for (SDL_GameController* controller : controllers) {
        SDL_GameControllerClose(controller);
    }

    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}