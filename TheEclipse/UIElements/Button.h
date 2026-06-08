#pragma once
#include <SFML/Graphics.hpp>
#include <functional>

class Button {
protected:
	
	const sf::Texture& texture_non_chosen;
	const sf::Texture& texture_chosen;
	const sf::Font& font;

	sf::Sprite sprite;
	sf::Text text;

	sf::Color color_chosen;
	sf::Color color_non_chosen;
	sf::FloatRect bounds;
	std::string name;
	bool isChosen = false;
	int text_size;
	sf::Vector2f m_offset;

public:
	Button(const sf::Texture& texture_button_non_chosen,
		const sf::Texture& texture_button_chosen,
		const sf::Vector2f& start_pos,
		std::string new_name,
		sf::String text1,
		const sf::Font& font1,
		sf::Color new_color1,
		sf::Color new_color2,
		int s,
		sf::Vector2f offset = sf::Vector2f(0,0));

	bool IsCursorCollision(sf::Vector2f cursor_pos);
	bool GetIsChosen();

	sf::Sprite& GetSprite();
	std::string GetName();
	sf::Text& GetText();

	std::function<void()> onClick;


	void SetChosen();
	void SetNonChosen();

	void SetPosition(sf::Vector2f new_pos){ 
		sprite.setPosition(new_pos);
		text.setPosition(new_pos + m_offset);
		bounds = sprite.getGlobalBounds();
	}

	void UpdateInfoText(const sf::String& infoStr, sf::Vector2f enemyPos, float enemyHeight) {

		text.setString(infoStr);
		sf::FloatRect textBounds = text.getLocalBounds();
		text.setOrigin(sf::Vector2f(textBounds.size.x / 2.f, 0.f));
		text.setPosition(sf::Vector2f(enemyPos.x, enemyPos.y + (enemyHeight / 2.f) + 45.f));
	}

};