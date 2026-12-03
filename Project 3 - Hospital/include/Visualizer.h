#ifndef VISUALIZER_H
#define VISUALIZER_H

#include <string>

#include <SFML/Graphics.hpp>

#include "Simulation.h"

class Visualizer {
public:
    static constexpr unsigned WINDOW_WIDTH = 1000;
    static constexpr unsigned WINDOW_HEIGHT = 700;

    // Opens the window and loads the font; throws std::runtime_error if no font can be loaded.
    Visualizer(Simulation& simulation, const std::string& fontPath);

    // Runs the window loop until the window is closed.
    void run();

private:
    enum class Tab { Waiting, Doctors, Lookup };

    // Processes window, mouse, keyboard, and text input events.
    void handleEvents();

    // Reacts to a left click at the given window position.
    void handleClick(float x, float y);

    // Appends typed characters to the lookup box and handles backspace and enter.
    void handleTextInput(unsigned codepoint);

    // Advances the simulation by one tick.
    void nextTick();

    // Parses the lookup box as "name, age, dob" and searches both B-Trees.
    void performLookup();

    // Clears the window and draws the current frame.
    void draw();

    // Draws the title, clock, summary counts, tab buttons, and Next Tick button.
    void drawHeader();

    // Draws the waiting patients in priority order.
    void drawWaitingTab();

    // Draws each doctor with shift, skill, and current patient.
    void drawDoctorsTab();

    // Draws the lookup box and the result of the last search.
    void drawLookupTab();

    // Draws the event log from the most recent tick.
    void drawLog();

    // Draws a line of text at the given position.
    void drawText(const std::string& text, float x, float y, unsigned size, sf::Color color);

    // Draws a labeled button, highlighted when active.
    void drawButton(const sf::FloatRect& rect, const std::string& label, bool active);

    // Maps a condition level from 0 to 10 to a green-to-red color.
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