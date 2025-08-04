#include "UI/LevelSelection/LevelSelectionUIController.h"
#include "Global/Config.h"
#include "Global/ServiceLocator.h"
#include "UI/UIElement/ImageView.h"
#include "UI/UIElement/ButtonView.h"
#include "Level/LevelNumber.h"
#include "Main/GameService.h"

namespace UI
{
    namespace LevelSelection
    {
        using namespace Global;
        using namespace UIElement;

        const float button_width = 400.f;
        const float button_height = 140.f;
        const float level_one_button_y_position = 500.f;
        const float level_two_button_y_position = 700.f;
        const float menu_button_y_position = 900.f;
        const float background_alpha = 85.f;

        float LevelSelectionUIController::calculateLeftOffsetForButton(float button_width) const
        {
            sf::RenderWindow* game_window = ServiceLocator::getInstance()->getGraphicService()->getGameWindow();
            float window_width = static_cast<float>(game_window->getSize().x);
            return (window_width - button_width) / 2.0f;
        }

        void LevelSelectionUIController::registerButtonCallback()
        {
            level_one_button->registerCallbackFuntion(std::bind(&LevelSelectionUIController::singleLinkedListButtonCallback, this));
            level_two_button->registerCallbackFuntion(std::bind(&LevelSelectionUIController::doubleLinkedListButtonCallback, this));
            menu_button->registerCallbackFuntion(std::bind(&LevelSelectionUIController::menuButtonCallback, this));
        }

        LevelSelectionUIController::LevelSelectionUIController()
        {
            background_image = new ImageView();
            level_one_button = new ButtonView();
            level_two_button = new ButtonView();
            menu_button = new ButtonView();
        }

        LevelSelectionUIController::~LevelSelectionUIController()
        {
            delete background_image;
            delete level_one_button;
            delete level_two_button;
            delete menu_button;
        }

        void LevelSelectionUIController::initialize()
        {
            sf::RenderWindow* game_window = ServiceLocator::getInstance()->getGraphicService()->getGameWindow();
            background_image->initialize(Config::background_texture_path, game_window->getSize().x, game_window->getSize().y, sf::Vector2f(0, 0));
            background_image->setImageAlpha(background_alpha);

            float left_offset = calculateLeftOffsetForButton(button_width);
            level_one_button->initialize("Single Linked List", Config::single_linked_list_button_texture_path, button_width, button_height, sf::Vector2f(left_offset, level_one_button_y_position));
            level_two_button->initialize("Double Linked List", Config::double_linked_list_button_texture_path, button_width, button_height, sf::Vector2f(left_offset, level_two_button_y_position));
            menu_button->initialize("Menu", Config::menu_button_texture_path, button_width, button_height, sf::Vector2f(left_offset, menu_button_y_position));

            registerButtonCallback();
        }

        void LevelSelectionUIController::singleLinkedListButtonCallback()
        {
            Main::GameService::setGameState(Main::GameState::GAMEPLAY);
            ServiceLocator::getInstance()->getLevelService()->createLevel(Level::LevelNumber::ONE);
        }

        void LevelSelectionUIController::doubleLinkedListButtonCallback()
        {
            Main::GameService::setGameState(Main::GameState::GAMEPLAY);
            ServiceLocator::getInstance()->getLevelService()->createLevel(Level::LevelNumber::TWO);
        }

        void LevelSelectionUIController::menuButtonCallback()
        {
            Main::GameService::setGameState(Main::GameState::MAIN_MENU);    
        }

        void LevelSelectionUIController::update()
        {
           
        }

        void LevelSelectionUIController::render()
        {
                
        }

        void LevelSelectionUIController::show()
        {
            
        }
    }
}