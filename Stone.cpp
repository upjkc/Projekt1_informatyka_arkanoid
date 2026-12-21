#include <SFML/Graphics.hpp>
#include <array>
#include <cmath>
#include "Stone.h"


const std::array<sf::Color, 4> Stone::m_colorLUT = {
sf::Color::Transparent, // L = 0
sf::Color::Green,			// L=1
sf::Color::Yellow,		// L=2
sf::Color::Red			// L=3
};


Stone::Stone(sf::Vector2f startPos, sf::Vector2f rozmiar, int L)
	: m_punktyZycia(L), m_jestZniszczony(false) {
	this->setPosition(startPos);
	this->setSize(rozmiar);
	this->setOutlineThickness(2.f);
	aktualizujKolor();
}


void Stone::trafienie() {
	if (m_jestZniszczony == true) {
		return;
	}

	m_punktyZycia -= 1;
	aktualizujKolor();

	if (m_punktyZycia <= 0) {
		m_jestZniszczony = true;
	}
};

void Stone::aktualizujKolor() {
	if (m_punktyZycia >= 0 && m_punktyZycia < 4) {
		this->setFillColor(m_colorLUT[m_punktyZycia]);
	}
};

void Stone::draw(sf::RenderTarget& target) const {
	if (!m_jestZniszczony) {
		target.draw(*this);
	}
}

bool Stone::isDestroyed() const { return m_jestZniszczony; }

int Stone::getHP() const {
	return m_punktyZycia;
}

