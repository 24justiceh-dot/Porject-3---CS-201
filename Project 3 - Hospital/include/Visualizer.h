#ifndef VISUALIZER_H
#define VISUALIZER_H

#include <string>

#include <SFML/Graphics.hpp>

#include "Simulation.h"

class Visualizer {
public:
    static constexpr unsigned WINDOW_WIDTH = 1000;
    static constexpr unsigned WINDOW_HEIGHT = 700;

    // opens the window and loads the font
    Visualizer(Simulation& simulation, const std::string& fontPath);

    // runs the window loop
    void run();

private:
    enum class Tab { Waiting, Doctors, Lookup };

    // processes window, mouse, keyboard, and text input
    void handleEvents();

    // reacts to a left click at the inputed window position
    void handleClick(float x, float y);

    // adds characters to lookup box
    void handleTextInput(unsigned codepoint);

    // advances the simulation by one tick
    void nextTick();

    // pharses the lookup box as "name, age, dob" 
    // searches both B-Trees.
    void performLookup();

    // clears window and draws frame
    void draw();

    // draws title, clock, summary counts, tab buttons, and Next Tick button
    void drawHeader();

    // draws waiting patients in priority order
    void drawWaitingTab();

    // draws each doctor with shift, skill, and current patient
    void drawDoctorsTab();

    // draws the lookup box/ result of last search
    void drawLookupTab();

    // draws event log from most recent tick
    void drawLog();

    // draws a line of text at given position
    void drawText(const std::string& text, float x, float y, unsigned size, sf::Color color);

    // draws a labeled button
    // highlighted when active
    void drawButton(const sf::FloatRect& rect, const std::string& label, bool active);

    // maps condition level from 0 to 10 to a green-to-red color
    static sf::Color conditionColor(int condition);

    Simulation& simulation_;
    sf::RenderWindow window_;
    sf::Font font_;
    Tab tab_;
    std::string lookupInput_;
    std::string lookupResult_;
    sf::FloatRect nextButton_;
    sf::FloatRect tabButtons_[3];
};

#endif
