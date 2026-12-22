#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include <string>
#include <iostream>
#include <fstream>
#include <algorithm>

class Menu {
public:
    static const int MAX_LICZBA_POZIOMOW = 4;

private:
    int m_selectedItemIndex;
    sf::Font m_font;
    std::vector<sf::Text> m_menu;
    sf::Text m_scoresText;

    std::vector<int> wczytajWyniki() const {
        std::vector<int> wyniki;
        std::ifstream file("wyniki.txt");
        int w;
        while (file >> w) {
            wyniki.push_back(w);
        }
        std::sort(wyniki.begin(), wyniki.end());
        std::reverse(wyniki.begin(), wyniki.end());
        while (wyniki.size() > 5) {
            wyniki.pop_back();
        }
        return wyniki;
    }

public:
    Menu(float width, float height) : m_selectedItemIndex(0) {
        if (!m_font.loadFromFile("arial.ttf")) {
            if (!m_font.loadFromFile("C:/Windows/Fonts/arial.ttf")) {
                std::cout << "Nie udalo sie zaladowac czcionki arial.ttf!\n";
            }
        }

        std::vector<std::string> opcje = { "Nowa gra", "Wczytaj gre", "Wyniki", "Wyjscie" };

        for (int i = 0; i < MAX_LICZBA_POZIOMOW; i++) {
            sf::Text text;
            text.setFont(m_font);
            text.setString(opcje[i]);
            text.setCharacterSize(36);
            text.setFillColor(i == 0 ? sf::Color(57, 255, 20) : sf::Color::White);
            text.setPosition(width / 2.f - 95.f, (height / (MAX_LICZBA_POZIOMOW + 1)) * (float)(i + 1) - 18.f);
            m_menu.push_back(text);
        }

        m_scoresText.setFont(m_font);
        m_scoresText.setCharacterSize(28);
        m_scoresText.setFillColor(sf::Color::White);
        m_scoresText.setPosition(width / 2.f - 180.f, height / 2.f - 130.f);
        odswiezWyniki();
    }

    void odswiezWyniki() {
        std::vector<int> wyniki = wczytajWyniki();
        std::string tekst = "NAJLEPSZE WYNIKI:\n\n";

        if (wyniki.empty()) {
            tekst += "Brak zapisanych wynikow.\n";
        }
        else {
            for (int i = 0; i < (int)wyniki.size(); i++) {
                tekst += std::to_string(i + 1) + ". " + std::to_string(wyniki[i]) + " pkt\n";
            }
        }

        tekst += "\nESC lub Enter - powrot do menu";
        m_scoresText.setString(tekst);
    }

    void zapiszWynik(int punkty) {
        if (punkty <= 0) {
            return;
        }

        std::vector<int> wyniki = wczytajWyniki();
        wyniki.push_back(punkty);
        std::sort(wyniki.begin(), wyniki.end());
        std::reverse(wyniki.begin(), wyniki.end());
        while (wyniki.size() > 5) {
            wyniki.pop_back();
        }

        std::ofstream file("wyniki.txt");
        if (!file.is_open()) {
            std::cout << "Blad zapisu pliku wyniki.txt!\n";
            return;
        }
        for (int x : wyniki) {
            file << x << "\n";
        }
        file.close();

        std::cout << "Zapisano wynik: " << punkty << " pkt\n";
        odswiezWyniki();
    }

    void draw(sf::RenderTarget& target) const {
        for (const auto& item : m_menu) {
            target.draw(item);
        }
    }

    void drawScores(sf::RenderTarget& target) const {
        target.draw(m_scoresText);
    }

    void moveUp() {
        if (m_selectedItemIndex - 1 >= 0) {
            m_menu[m_selectedItemIndex].setFillColor(sf::Color::White);
            m_selectedItemIndex--;
            m_menu[m_selectedItemIndex].setFillColor(sf::Color(57, 255, 20));
        }
    }

    void moveDown() {
        if (m_selectedItemIndex + 1 < MAX_LICZBA_POZIOMOW) {
            m_menu[m_selectedItemIndex].setFillColor(sf::Color::White);
            m_selectedItemIndex++;
            m_menu[m_selectedItemIndex].setFillColor(sf::Color(57, 255, 20));
        }
    }

    int getSelectedItem() const {
        return m_selectedItemIndex;
    }
};