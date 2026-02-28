#include <ControllerManager.hpp>

#include <iostream>

void ControllerManager::AddControllerAction(const std::string& name,
	int buttonCode, int controllerIndex) {
	controllerButtonName.emplace(name, ControllerButton{buttonCode, controllerIndex});
	controllerButtonDown.emplace(ControllerButton{buttonCode, controllerIndex}, false);
}

void ControllerManager::ControllerButtonDown(ControllerButton button) {
	auto it = controllerButtonDown.find(button);
	if (it != controllerButtonDown.end()) {
		controllerButtonDown[button] = true;
	}
}

void ControllerManager::ControllerButtonUp(ControllerButton button) {
	auto it = controllerButtonDown.find(button);
	if (it != controllerButtonDown.end()) {
		controllerButtonDown[button] = false;
		controllerButtonContinuosPress[button] = false;
	}
}

bool ControllerManager::IsControllerActionJustPressed(const std::string& action) {
	bool result = false;
	auto it = controllerButtonName.find(action);
	if (it != controllerButtonName.end()) {
		result = !controllerButtonContinuosPress[controllerButtonName[action]] && controllerButtonDown[controllerButtonName[action]];
		if (result) controllerButtonContinuosPress[controllerButtonName[action]] = true;
	}
	return result;
}