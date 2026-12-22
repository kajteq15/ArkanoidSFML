#include <SFML/Graphics.hpp>
#include <iostream>
#include <string>
#include "Game.h"
#include "Menu.h"
#include "GameState.h"

enum class AppState { Menu, Playing, Scores, Exiting };

int main()
{
    sf::RenderWindow window(sf::VideoMode(800, 600), "Arkanoid");
    window.setFramerateLimit(60);

    Menu menu(static_cast<float>(window.getSize().x), static_cast<float>(window.getSize().y));
    Game game;
    sf::Clock deltaClock;
    AppState currentState = AppState::Menu;
    int ostatniePunkty = -1;

    while (window.isOpen())
    {
        sf::Time dt = deltaClock.restart();

        sf::Event event;
        while (window.pollEvent(event))
        {
            if (event.type == sf::Event::Closed) {
                window.close();
            }

            if (event.type == sf::Event::KeyPressed) {
                if (currentState == AppState::Menu) {
                    if (event.key.code == sf::Keyboard::Up) {
                        menu.moveUp();
                    }
                    else if (event.key.code == sf::Keyboard::Down) {
                        menu.moveDown();
                    }
                    else if (event.key.code == sf::Keyboard::Return) {
                        if (menu.getSelectedItem() == 0) {
                            game.reset();
                            ostatniePunkty = -1;
                            currentState = AppState::Playing;
                        }
                        else if (menu.getSelectedItem() == 1) {
                            GameState state;
                            if (state.loadFromFile("zapis.txt")) {
                                state.apply(game.getPaletka(), game.getPilka(), game.getBloki());
                                ostatniePunkty = -1;
                                std::cout << "Gra wczytana!\n";
                                currentState = AppState::Playing;
                            }
                            else {
                                std::cout << "Blad wczytywania pliku zapis.txt!\n";
                            }
                        }
                        else if (menu.getSelectedItem() == 2) {
                            menu.odswiezWyniki();
                            currentState = AppState::Scores;
                        }
                        else if (menu.getSelectedItem() == 3) {
                            currentState = AppState::Exiting;
                        }
                    }
                }
                else if (currentState == AppState::Playing) {
                    if (event.key.code == sf::Keyboard::Escape) {
                        window.setTitle("Arkanoid");
                        currentState = AppState::Menu;
                    }
                    else if (event.key.code == sf::Keyboard::F5) {
                        GameState state;
                        state.capture(game.getPaletka(), game.getPilka(), game.getBloki());
                        if (state.saveToFile("zapis.txt")) {
                            std::cout << "Gra zapisana!\n";
                        }
                        else {
                            std::cout << "Blad zapisu do pliku zapis.txt!\n";
                        }
                    }
                }
                else if (currentState == AppState::Scores) {
                    if (event.key.code == sf::Keyboard::Escape || event.key.code == sf::Keyboard::Return) {
                        currentState = AppState::Menu;
                    }
                }
            }
        }

        if (currentState == AppState::Exiting) {
            window.close();
        }

        if (currentState == AppState::Playing) {
            game.update(dt);

            if (game.getPunkty() != ostatniePunkty) {
                ostatniePunkty = game.getPunkty();
                window.setTitle("Arkanoid | Punkty: " + std::to_string(ostatniePunkty));
            }

            if (game.isGameOver()) {
                menu.zapiszWynik(game.getPunkty());
                game.reset();
                ostatniePunkty = -1;
                window.setTitle("Arkanoid");
                currentState = AppState::Menu;
            }
        }

        window.clear(sf::Color(20, 20, 30));

        if (currentState == AppState::Menu) {
            menu.draw(window);
        }
        else if (currentState == AppState::Playing) {
            game.render(window);
        }
        else if (currentState == AppState::Scores) {
            menu.drawScores(window);
        }

        window.display();
    }

    return 0;
}