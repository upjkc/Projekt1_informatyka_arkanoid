//#pragma once
//#include <SFML/Graphics.hpp>
//#include <vector>
//
//#define MAX_LICZBA_POZIOMOW 3
//
//class Menu {
//private:
//    sf::Font font;
//    std::vector<sf::Text> menu;
//    int selectedItem = 0;
//
//public:
//    Menu(float width, float height) {
//        if (!font.openFromFile("arial.ttf")) return;
//
//        sf::Text t(font);
//        t.setFont(font);
//        t.setFillColor(sf::Color::Cyan);
//        t.setString("Nowa gra");
//        t.setCharacterSize(24);
//        t.setPosition(sf::Vector2f(width / 3, height / (MAX_LICZBA_POZIOMOW + 1) * 1));
//        menu.push_back(t);
//
//        t.setFillColor(sf::Color::White);
//        t.setString("Ostatnie wyniki");
//        t.setPosition(sf::Vector2f(width / 3, height / (MAX_LICZBA_POZIOMOW + 1) * 2));
//        menu.push_back(t);
//
//        t.setFillColor(sf::Color::White);
//        t.setString("Wyjscie");
//        t.setPosition(sf::Vector2f(width / 3, height / (MAX_LICZBA_POZIOMOW + 1) * 3));
//        menu.push_back(t);
//    }
//
//    void draw(sf::RenderWindow& window) {
//        for (int i = 0; i < MAX_LICZBA_POZIOMOW; i++) {
//            window.draw(menu[i]);
//        }
//    }
//
//    void przesunG() {
//        menu[selectedItem].setFillColor(sf::Color::White);
//        menu[selectedItem].setStyle(sf::Text::Regular);
//        selectedItem = (selectedItem - 1 + MAX_LICZBA_POZIOMOW) % MAX_LICZBA_POZIOMOW;
//        menu[selectedItem].setFillColor(sf::Color::Cyan);
//        menu[selectedItem].setStyle(sf::Text::Bold);
//    }
//
//    void przesunD() {
//        menu[selectedItem].setFillColor(sf::Color::White);
//        menu[selectedItem].setStyle(sf::Text::Regular);
//        selectedItem = (selectedItem + 1) % MAX_LICZBA_POZIOMOW;
//        menu[selectedItem].setFillColor(sf::Color::Cyan);
//        menu[selectedItem].setStyle(sf::Text::Bold);
//    }
//
//    int getSelectedItem() { return selectedItem; }
//};
//
//void myDelay(int opoznienie) {
//    sf::Clock zegar;
//    while (zegar.getElapsedTime().asMilliseconds() < opoznienie);
//}