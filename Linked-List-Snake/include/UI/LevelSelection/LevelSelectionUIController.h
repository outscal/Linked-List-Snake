#pragma once
#include "UI/Interface/IUIController.h"

namespace UI
{
    namespace UIElement
    {
        class ImageView;
        class ButtonView;
    }

    namespace LevelSelection
    {
        class LevelSelectionUIController : public Interface::IUIController
        {
        private:
            UIElement::ImageView* background_image;
            UIElement::ButtonView* level_one_button;
            UIElement::ButtonView* level_two_button;
            UIElement::ButtonView* menu_button;

            float calculateLeftOffsetForButton(float button_width) const;

            void singleLinkedListButtonCallback();
            void doubleLinkedListButtonCallback();
            void menuButtonCallback();
            void registerButtonCallback();

        public:
            LevelSelectionUIController();
            ~LevelSelectionUIController();

            void initialize() override;
            void update() override;
            void render() override;
            void show() override;
        };
    }
}
