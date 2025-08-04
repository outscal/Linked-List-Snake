#include "UI/UIService.h"
#include "Main/GameService.h"
#include "UI/UIElement/TextView.h"

namespace UI
{
	using namespace Main;
	using namespace MainMenu;
	using namespace SplashScreen;
	using namespace Instructions;
	using namespace Credits;
	using namespace UIElement;
	using namespace Interface;
	using namespace LevelSelection; // Add this for namespace usage

	UIService::UIService()
	{
		splash_screen_controller = nullptr;
		main_menu_controller = nullptr;
		instructions_screen_ui_controller = nullptr;
		credits_screen_ui_controller = nullptr;
		level_selection_ui_controller = nullptr; // Initialize new controller

		createControllers();
	}

	void UIService::createControllers()
	{
		splash_screen_controller = new SplashScreenUIController();
		main_menu_controller = new MainMenuUIController();
		instructions_screen_ui_controller = new InstructionsScreenUIController();
		credits_screen_ui_controller = new CreditsScreenUIController();
		level_selection_ui_controller = new LevelSelectionUIController(); // Create new controller

	}

	UIService::~UIService()
	{
		destroy();
	}

	void UIService::initialize()
	{
		TextView::initializeTextView();
		initializeControllers();
	}

	void UIService::update()
	{
		IUIController* ui_controller = getCurrentUIController();
		if (ui_controller) ui_controller->update();
		
		level_selection_ui_controller->update(); // Update LevelSelection UI
	}

	void UIService::render()
	{
		IUIController* ui_controller = getCurrentUIController();
		if (ui_controller) ui_controller->render();
		
		level_selection_ui_controller->render(); // Render LevelSelection UI
	}

	void UIService::showScreen()
	{
		IUIController* ui_controller = getCurrentUIController();
		if (ui_controller) ui_controller->show();
	}

	void UIService::initializeControllers()
	{
		splash_screen_controller->initialize();
		main_menu_controller->initialize();
		instructions_screen_ui_controller->initialize();
		credits_screen_ui_controller->initialize();
		level_selection_ui_controller->initialize(); // Initialize LevelSelection UI
	}

	IUIController* UIService::getCurrentUIController()
	{
		switch (GameService::getGameState())
		{
		case GameState::SPLASH_SCREEN:
			return splash_screen_controller;

		case GameState::MAIN_MENU:
			return main_menu_controller;

		case GameState::INSTRUCTIONS:
			return instructions_screen_ui_controller;

		case GameState::CREDITS:
			return credits_screen_ui_controller;

		default:
			return nullptr;
		}
	}

	void UIService::destroy()
	{
		delete(splash_screen_controller);
		delete(main_menu_controller);
		delete(instructions_screen_ui_controller);
		delete(credits_screen_ui_controller);
		delete(level_selection_ui_controller);
	}

	void UI::UIService::showLevelSelectionUI()
	{
		level_selection_ui_controller->show();
	}
}