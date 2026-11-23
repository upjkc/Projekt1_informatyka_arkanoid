#include <SFML/Graphics.hpp>
#include <array>
#include <cmath>
#include "Stone.h"


const std::array<sf::Color, 4> Stone::m_colorLUT = {
sf::Color::Transparent, // L = 0
sf::Color::Red,			// L=1
sf::Color::Yellow,		// L=2
sf::Color::Blue			// L=3
};





void Stone::trafienie() {
	if (m_jestZniszczony == true) {
		return;
	}

	m_punktyzycia -= 1;
	aktualizujKolor();

	if (m_punktyzycia == 0) {
		m_jestZniszczony == true;
	}
};

void Stone::aktualizujKolor() {
	if (m_punktyzycia >= 0 && m_punktyzycia <= 3) {
		this->setFillColor(m_colorLUT[m_punktyzycia]);
	}
};

void Stone::draw(sf::RenderTarget& target) const {
	if (m_jestZniszczony == false) {
		target.draw(*this);
	}
}

bool Stone::isDestroyed() const { return m_jestZniszczony; }

