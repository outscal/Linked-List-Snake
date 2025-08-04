#pragma once
#include <UI/UIElement/RectangleShapeView.h>

namespace Level {

	class LevelView {

	private:

		const sf::Color background_color = sf::Color(180, 200, 160);
		UI::UIElement::RectangleShapeView* background_rectangle;
		UI::UIElement::RectangleShapeView* border_rectangle;
		sf::Color border_color = sf::Color::Black;

		
		
		

		float grid_width;
		float grid_height;

		void initializeBackground();
		void calculateGridExtents();
		void initializeBorder();
		void createViews();
		void destroy();

	public:

		LevelView();
		~LevelView();

		void initialize();
		void update();
		void render();

		
		float getGridWidth() const;
		float getGridHeight() const;

		static const int border_thickness = 10;
		static const int border_offset_left = 40;
		static const int border_offset_top = 40;
	};

}