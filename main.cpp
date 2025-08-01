#include <SFML/Graphics.hpp>
#include <SFML/System.hpp>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Devices.Geolocation.h>
#include <winrt/base.h>  // per init_apartment
#include <iostream>
#include "button.h"
#include "text.h"

using namespace winrt;
using namespace Windows::Devices::Geolocation;

// dichiarazioni funzioni
int intervento(sf::RenderWindow& window);
int paginariservata(sf::RenderWindow& window);

int main() {
    sf::RenderWindow window(sf::VideoMode(800, 600), "SOS - APP ");
    sf::Event event;

    window.setFramerateLimit(60);

    // Caricamento del font PRIMA di creare le textbox
    sf::Font font;
    if (!font.loadFromFile("font/G_ari_bd.ttf")) {
        std::cerr << "Errore nel caricamento del font!" << std::endl;
        return -1;
    }

    // SFONDO
    sf::Texture texture;
    if (!texture.loadFromFile("assets/sfondo.png")) {
        std::cerr << "Failed to create texture from file!" << std::endl;
        return -1;
    }
    sf::Sprite sprite(texture);

    // BOTTONESOS
    ButtonSOS bS(270, 150, 200, 60, "SOS");

    // TEXTBOX (ora font è caricato)
    textb box1(font, {450, 500}, {250, 40});
    textb box2(font, {450, 550}, {250, 40});
    

    //Testo Introduzione
    sf::Text typeI;
    typeI.setFont(font);
    typeI.setCharacterSize(40);
    typeI.setFillColor(sf::Color::Red);
    typeI.setOutlineColor(sf::Color::Black);
    typeI.setOutlineThickness(5.0f);
    typeI.setPosition(180, 50);
    typeI.setString("RICHIESTA DI AIUTO");

    //Testo Accesso Riservato
    sf::Text access;
    access.setFont(font);
    access.setCharacterSize(30);
    access.setFillColor(sf::Color::Red);
    access.setOutlineColor(sf::Color::Black);
    access.setOutlineThickness(5.0f);
    access.setPosition(450, 450);
    access.setString("ACCESSO RISERVATO");

    // CICLO PRINCIPALE
    while (window.isOpen()) {
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) {
                window.close();
            }

            // Gestione click da mouse (desktop)
            if (event.type == sf::Event::MouseButtonPressed) {
                sf::Vector2f mousePos = window.mapPixelToCoords(sf::Mouse::getPosition(window));
                if (bS.isClicked(mousePos)) {
                    std::cout << "Bottone cliccato (mouse)\n";
                    intervento(window);
                }

                // Gestione focus per textbox
                if (box1.contains(mousePos)) {
                    box1.setFocus(true);
                    box2.setFocus(false);
                }
                else if (box2.contains(mousePos)) {
                    box2.setFocus(true);
                    box1.setFocus(false);
                }
                else {
                    box1.setFocus(false);
                    box2.setFocus(false);
                }

               
            }

            // Passa l'evento alle textbox con focus
            box1.addEvent(event);
            box2.addEvent(event);

            std::string username = box1.getText();
            std::string password = box2.getText();

            if (username == "admin" && password == "2709") {
               paginariservata(window);
            }


            // Gestione touch (Android)
            if (event.type == sf::Event::TouchBegan) {
                sf::Vector2f touchPos = window.mapPixelToCoords({event.touch.x, event.touch.y});
                if (bS.isClicked(touchPos)) {
                    std::cout << "Bottone toccato (touch)\n";
                }
            }
        }

        
        window.clear(sf::Color::Black);
        window.draw(sprite);
        window.draw(typeI);
        window.draw(access);
        box1.draw(window);
        box2.draw(window);
        bS.draw(window);
        window.display();
    }

    return 0;
}


int intervento(sf::RenderWindow& window) {

   
    init_apartment();



    sf::RenderWindow window2(sf::VideoMode(800, 600), "Intervento");
    sf::Event event2;

    window2.setFramerateLimit(60);

    // SFONDO
    sf::Texture texture;
    if (!texture.loadFromFile("assets/sfondo.png")) {
        std::cerr << "Failed to create texture from file!" << std::endl;
        return -1;
    }
    sf::Sprite sprite(texture);

    // Caricamento del font
    sf::Font font;
    if (!font.loadFromFile("font/G_ari_bd.ttf")) {
        std::cerr << "Errore nel caricamento del font!" << std::endl;
        return -1;
    }

    textb box1I(font, {270, 450}, {200, 35});
    textb box2I(font, {270, 505}, {200, 35});

    //Testo Tipologia Intervento
    sf::Text typeI2;
    typeI2.setFont(font);
    typeI2.setCharacterSize(40);
    typeI2.setFillColor(sf::Color::Red);
    typeI2.setOutlineColor(sf::Color::Black);
    typeI2.setOutlineThickness(5.0f);
    typeI2.setPosition(145, 50);
    typeI2.setString("TIPOLOGIA INTERVENTO");

    //Testo Nome
    sf::Text name;
    name.setFont(font);
    name.setCharacterSize(30);
    name.setFillColor(sf::Color::Red);
    name.setOutlineColor(sf::Color::Black);
    name.setOutlineThickness(5.0f);
    name.setPosition(105, 450);
    name.setString("NOME: ");

    //Testo Cognome
    sf::Text surname;
    surname.setFont(font);
    surname.setCharacterSize(30);
    surname.setFillColor(sf::Color::Red);
    surname.setOutlineColor(sf::Color::Black);
    surname.setOutlineThickness(5.0f);
    surname.setPosition(37, 500);
    surname.setString("COGNOME: ");

    //Bottoni
    ButtonSOS bStradale(270, 150, 200, 60, "Incidente Stradale");
    ButtonSOS bGuasto(270, 250, 200, 60, "Guasto Motore");
    ButtonSOS bForatura(270, 350, 200, 60, "Foratura");
    ButtonSOS bINVIA(550, 450, 205 , 80, "INVIA POSIZIONE");

    bool bST = false;
    bool bGU = false;
    bool bFO = false;

    // CICLO PRINCIPALE
    while (window2.isOpen()) {
        while (window2.pollEvent(event2)) {
            if (event2.type == sf::Event::Closed) {
                //window2.close();
            }

             // Gestione click da mouse (desktop)
            if (event2.type == sf::Event::MouseButtonPressed) {
                sf::Vector2f mousePos2 = window.mapPixelToCoords(sf::Mouse::getPosition(window2));
                if(bStradale.isClicked(mousePos2)) {
                    std::cout << "\n Incidente Stradale Segnalato";
                    bST = true;
                }
                if(bGuasto.isClicked(mousePos2)) {
                    std::cout << "\n Guasto Motore Segnalato";
                    bGU = true;
                }
                if(bForatura.isClicked(mousePos2)) {
                    std::cout << "\n Foratura Pneumatico Segnalato";
                    bFO = true;
                }

                // Gestione focus per textbox
                if (box1I.contains(mousePos2)) {
                    box1I.setFocus(true);
                    box2I.setFocus(false);
                }
                else if (box2I.contains(mousePos2)) {
                    box2I.setFocus(true);
                    box1I.setFocus(false);
                }
                else {
                    box1I.setFocus(false);
                    box2I.setFocus(false);
                }

                
                //salva dati
                std::string name = box1I.getText();
                std::string surname = box2I.getText();


                //bottone invia
                if(bINVIA.isClicked(mousePos2)){

                   std::cout<<"\n -dati raccolti-";
                   std::cout<<"\n nome : "<<name;
                   std::cout<<"\n cognome: "<<surname;

                   window2.close();
                   try {
                        Geolocator locator;

                        // Chiamata sincrona (bloccante) per ottenere la posizione
                        auto pos = locator.GetGeopositionAsync().get();

                        auto coord = pos.Coordinate().Point().Position();
                        std::wcout << L"\n Latitude: " << coord.Latitude ;
                        std::wcout << L"\n Longitude: " << coord.Longitude << L"\n";
                    }
                    catch (const hresult_error& ex) {
                        std::wcerr << L"Errore localizzazione: " << ex.message().c_str() << L"\n";
                    }
                  
                }

                
            }


        
            // Passa l'evento alle textbox con focus
            box1I.addEvent(event2);
            box2I.addEvent(event2);



           
            

        }

       

        window2.clear(sf::Color::Black);
        window2.draw(sprite);
        window2.draw(typeI2);
        window2.draw(name);
        window2.draw(surname);
        box1I.draw(window2);
        box2I.draw(window2);
        bStradale.draw(window2);
        bForatura.draw(window2);
        bGuasto.draw(window2);
        bINVIA.draw(window2);
        window2.display();
    }

    return 0;
}



int paginariservata(sf::RenderWindow& window){

   

    sf::RenderWindow window3(sf::VideoMode(800, 600), "Intervento");
    sf::Event event3;

    window3.setFramerateLimit(60);

    // SFONDO
    sf::Texture texture;
    if (!texture.loadFromFile("assets/sfondo.png")) {
        std::cerr << "Failed to create texture from file!" << std::endl;
        return -1;
    }
    sf::Sprite sprite(texture);


    // CICLO PRINCIPALE
    while (window3.isOpen()) {
        while (window3.pollEvent(event3)) {
            if (event3.type == sf::Event::Closed) {
                window3.close();
            }
        }

        

        window3.clear(sf::Color::Black);
        window3.display();
    }

    return 0;
}