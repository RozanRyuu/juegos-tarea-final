#ifndef CONTROLLERMANAGER_HPP
#define CONTROLLERMANAGER_HPP

#include <SDL2/SDL.h>

#include <map>
#include <string>
#include <tuple>

struct ControllerButton {
	int buttonCode;
	int controllerIndex;

	// Se sobrecargan los operadores para poder realizar búsquedas en los mapas
	bool operator==(const ControllerButton& other) const {
		return buttonCode == other.buttonCode && controllerIndex == other.controllerIndex;
	}
	bool operator<(const ControllerButton& other) const {
		return controllerIndex < other.controllerIndex || (controllerIndex == other.controllerIndex && buttonCode < other.buttonCode);
	}
	bool operator>(const ControllerButton& other) const {
		return controllerIndex > other.controllerIndex || (controllerIndex == other.controllerIndex && buttonCode > other.buttonCode);
	}
	bool operator<=(const ControllerButton& other) const {
		return controllerIndex <= other.controllerIndex || (controllerIndex == other.controllerIndex && buttonCode <= other.buttonCode);
	}
	bool operator>=(const ControllerButton& other) const {
		return controllerIndex >= other.controllerIndex || (controllerIndex == other.controllerIndex && buttonCode >= other.buttonCode);
	}
	bool operator!=(const ControllerButton& other) const {
		return controllerIndex != other.controllerIndex || buttonCode != other.buttonCode;
	}
};

class ControllerManager {
    private:
        std::map<std::string, int> actionKeyName;
        std::map<int, bool> keyDown;
		std::map<int, bool> continuosPress;

        std::map<std::string, int> mouseButtonName;
        std::map<int, bool> mouseButtonDown;
        int mousePosX;
        int mousePosY;

		std::map<std::string, ControllerButton> controllerButtonName;
		std::map<ControllerButton, bool> controllerButtonDown;
		std::map<ControllerButton, bool> controllerButtonContinuosPress;

    public:
        ControllerManager();
        ~ControllerManager();
        
        void Clear();

        void AddActionKey(const std::string& action, int keyCode);
        void KeyDown(int keyCode);
        void KeyUp(int keyCode);

		void AddControllerAction(const std::string& name, int buttonCode, int controllerIndex);
		void ControllerButtonDown(ControllerButton button);
		void ControllerButtonUp(ControllerButton button);
		bool IsControllerActionJustPressed(const std::string& action);

        bool IsActionActivate(const std::string& action);
		bool IsActionJustPressed(const std::string& action);

        void AddMouseButton(const std::string& name, int buttonCode);
        void MouseButtonDown(int buttonCode);
        void MouseButtonUp(int buttonCode);
        bool IsMouseButtonDown(const std::string& name);
        void SetMousePosition(int x, int y);
        std::tuple<int,int> GetMousePosition();
};

#endif  // CONTROLLERMANAGER_HPP