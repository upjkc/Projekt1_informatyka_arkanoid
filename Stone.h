#include <SFML/Graphics.hpp>
#include <array>


class Stone : public sf::RectangleShape {
private:
	int m_punktyzycia;
	bool m_jestZniszczony;
	static const std::array<sf::Color, 4> m_colorLUT;

public:
	Stone(sf::Vector2f startPos, sf::Vector2f rozmiar, int L, int m_punktyzycia, bool m_jestZniszczony) {
		m_punktyzycia = L;
		m_jestZniszczony = false;
		this->setPosition(startPos);
		this->setSize(rozmiar);
		setOutlineThickness(2.f);
		//aktualizujKolor();
	}

	void trafienie();
	void aktualizujKolor();
	bool isDestroyed() const;
	void draw(sf::RenderTarget& target) const;

};