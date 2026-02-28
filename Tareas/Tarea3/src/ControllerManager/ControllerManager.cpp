#include "ControllerManager.hpp"

#include <iostream>

ControllerManager::ControllerManager() {
    std::cout << "[CONTROLLERMANAGER] se ejecuta constructor" << std::endl;
}

ControllerManager::~ControllerManager() {
    std::cout << "[CONTROLLERMANAGER] se ejecuta destructor" << std::endl;
}

void ControllerManager::Clear() {
    actionKeyName.clear();
    keyDown.clear();
}

void ControllerManager::AddActionKey(const std::string& action, int keyCode) {
    actionKeyName.emplace(action, keyCode);
    keyDown.emplace(keyCode, false);
	continuosPress.emplace(keyCode, false);
}

void ControllerManager::KeyDown(int keyCode) {
    auto it = keyDown.find(keyCode);
    if (it != keyDown.end()) {
        keyDown[keyCode] = true;
    }
}

void ControllerManager::KeyUp(int keyCode) {
    auto it = keyDown.find(keyCode);
    if (it != keyDown.end()) {
        keyDown[keyCode] = false;
		continuosPress[keyCode] = false;
    }
}

bool ControllerManager::IsActionActivate(const std::string& action) {
    bool result = false;
	auto it = actionKeyName.find(action);
	if (it != actionKeyName.end()) {
		result = keyDown[actionKeyName[action]];
	}
	return result;
}

bool ControllerManager::IsActionJustPressed(const std::string& action) {
	bool result = false;
	auto it = actionKeyName.find(action);
	if (it != actionKeyName.end()) {
		result = !continuosPress[actionKeyName[action]] && keyDown[actionKeyName[action]];
		if (result) continuosPress[actionKeyName[action]] = true;
	}
	return result;
}

void ControllerManager::AddMouseButton(const std::string& name, int buttonCode) {
    mouseButtonName.emplace(name, buttonCode);
    mouseButtonDown.emplace(buttonCode, false);
}

void ControllerManager::MouseButtonDown(int buttonCode) {
    auto it = mouseButtonDown.find(buttonCode);
    if (it != mouseButtonDown.end()) {
        mouseButtonDown[buttonCode] = true;
    }
}

void ControllerManager::MouseButtonUp(int buttonCode) {
    auto it = mouseButtonDown.find(buttonCode);
    if (it != mouseButtonDown.end()) {
        mouseButtonDown[buttonCode] = false;
    }
}

bool ControllerManager::IsMouseButtonDown(const std::string& name) {
    auto it = mouseButtonName.find(name);
    if (it != mouseButtonName.end()) {
        int buttonCode = mouseButtonName[name];
        return mouseButtonDown[buttonCode];
    }
    return false;
}

void ControllerManager::SetMousePosition(int x, int y) {
    mousePosX = x;
    mousePosY = y;
}

std::tuple<int,int> ControllerManager::GetMousePosition() {
    return {mousePosX, mousePosY};
}
