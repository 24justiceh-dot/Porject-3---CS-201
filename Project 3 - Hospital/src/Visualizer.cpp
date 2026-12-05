#include "Visualizer.h"

#include <algorithm>
#include <cstdint>
#include <optional>
#include <sstream>
#include <stdexcept>
#include <vector>

namespace {
const sf::Color BACKGROUND(24, 26, 32);
const sf::Color PANEL(38, 41, 50);
const sf::Color TEXT_MAIN(235, 237, 242);
const sf::Color TEXT_DIM(150, 156, 170);
const sf::Color ACCENT(70, 110, 200);
const sf::Color BUTTON(60, 64, 75);
const std::size_t MAX_ROWS = 12;
const float ROW_HEIGHT = 28.f;
const float LIST_TOP = 165.f;

std::string trimText(const std::string& text) {
    std::size_t begin = text.find_first_not_of(" \t");
    if (begin == std::string::npos) {
        return "";
    }
    std::size_t end = text.find_last_not_of(" \t");
    return text.substr(begin, end - begin + 1);
}

#if SFML_VERSION_MAJOR >= 3
// Builds a video mode from a width and height.
sf::VideoMode makeVideoMode(unsigned width, unsigned height) { return sf::VideoMode({width, height}); }

// Loads a font file; returns true on success.
bool loadFont(sf::Font& font, const std::string& path) { return font.openFromFile(path); }

// Builds a rectangle from left, top, width, and height.
sf::FloatRect makeRect(float left, float top, float width, float height) {
    return sf::FloatRect({left, top}, {width, height});
}

float rectLeft(const sf::FloatRect& r) { return r.position.x; }
float rectTop(const sf::FloatRect& r) { return r.position.y; }
float rectWidth(const sf::FloatRect& r) { return r.size.x; }
float rectHeight(const sf::FloatRect& r) { return r.size.y; }

// Returns true if the point lies inside the rectangle.
bool rectContains(const sf::FloatRect& r, float x, float y) { return r.contains({x, y}); }

// Builds a drawable text object using the given font.
sf::Text makeText(const sf::Font& font, const std::string& text, unsigned size) {
    return sf::Text(font, text, size);
}
#else
// Builds a video mode from a width and height.
sf::VideoMode makeVideoMode(unsigned width, unsigned height) { return sf::VideoMode(width, height); }

// Loads a font file; returns true on success.
bool loadFont(sf::Font& font, const std::string& path) { return font.loadFromFile(path); }

// Builds a rectangle from left, top, width, and height.
sf::FloatRect makeRect(float left, float top, float width, float height) {
    return sf::FloatRect(left, top, width, height);
}

float rectLeft(const sf::FloatRect& r) { return r.left; }
float rectTop(const sf::FloatRect& r) { return r.top; }
float rectWidth(const sf::FloatRect& r) { return r.width; }
float rectHeight(const sf::FloatRect& r) { return r.height; }

// Returns true if the point lies inside the rectangle.
bool rectContains(const sf::FloatRect& r, float x, float y) { return r.contains(x, y); }

// Builds a drawable text object using the given font.
sf::Text makeText(const sf::Font& font, const std::string& text, unsigned size) {
    return sf::Text(text, font, size);
}
#endif
}

Visualizer::Visualizer(Simulation& simulation, const std::string& fontPath)
    : simulation_(simulation),
      window_(makeVideoMode(WINDOW_WIDTH, WINDOW_HEIGHT), "Hospital Simulation",
              sf::Style::Titlebar | sf::Style::Close),
      tab_(Tab::Waiting) {
    const std::vector<std::string> candidates = {
        fontPath,
        "data/font.ttf",
        "/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf",
        "/usr/share/fonts/dejavu/DejaVuSans.ttf",
        "/usr/share/fonts/TTF/DejaVuSans.ttf",
        "/System/Library/Fonts/Supplemental/Arial.ttf",
        "C:/Windows/Fonts/arial.ttf"};
    bool loaded = false;
    for (const std::string& candidate : candidates) {
        if (!candidate.empty() && loadFont(font_, candidate)) {
            loaded = true;
            break;
        }
    }
    if (!loaded) {
        throw std::runtime_error("Could not load a font. Put a .ttf file at data/font.ttf");
    }

    window_.setFramerateLimit(60);
    for (int i = 0; i < 3; ++i) {
        tabButtons_[i] = makeRect(20.f + 130.f * static_cast<float>(i), 80.f, 120.f, 34.f);
    }
    nextButton_ = makeRect(static_cast<float>(WINDOW_WIDTH) - 170.f, 20.f, 150.f, 44.f);
}

// Runs the window loop until the window is closed.
void Visualizer::run() {
    while (window_.isOpen()) {
        handleEvents();
        draw();
    }
}

// Processes window, mouse, keyboard, and text input events.
void Visualizer::handleEvents() {
#if SFML_VERSION_MAJOR >= 3
    while (const std::optional<sf::Event> event = window_.pollEvent()) {
        if (event->is<sf::Event::Closed>()) {
            window_.close();
        } else if (const auto* click = event->getIf<sf::Event::MouseButtonPressed>()) {
            if (click->button == sf::Mouse::Button::Left) {
                handleClick(static_cast<float>(click->position.x), static_cast<float>(click->position.y));
            }
        } else if (const auto* typed = event->getIf<sf::Event::TextEntered>()) {
            if (tab_ == Tab::Lookup) {
                handleTextInput(static_cast<unsigned>(typed->unicode));
            }
        } else if (const auto* key = event->getIf<sf::Event::KeyPressed>()) {
            if (key->code == sf::Keyboard::Key::Right) {
                nextTick();
            }
        }
    }
#else
    sf::Event event;
    while (window_.pollEvent(event)) {
        switch (event.type) {
            case sf::Event::Closed:
                window_.close();
                break;
            case sf::Event::MouseButtonPressed:
                if (event.mouseButton.button == sf::Mouse::Left) {
                    handleClick(static_cast<float>(event.mouseButton.x),
                                static_cast<float>(event.mouseButton.y));
                }
                break;
            case sf::Event::TextEntered:
                if (tab_ == Tab::Lookup) {
                    handleTextInput(event.text.unicode);
                }
                break;
            case sf::Event::KeyPressed:
                if (event.key.code == sf::Keyboard::Right) {
                    nextTick();
                }
                break;
            default:
                break;
        }
    }
#endif
}

// Reacts to a left click at the given window position.
void Visualizer::handleClick(float x, float y) {
    if (rectContains(nextButton_, x, y)) {
        nextTick();
        return;
    }
    const Tab tabs[3] = {Tab::Waiting, Tab::Doctors, Tab::Lookup};
    for (int i = 0; i < 3; ++i) {
        if (rectContains(tabButtons_[i], x, y)) {
            tab_ = tabs[i];
        }
    }
}

// Appends typed characters to the lookup box and handles backspace and enter.
void Visualizer::handleTextInput(unsigned codepoint) {
    if (codepoint == 8) {
        if (!lookupInput_.empty()) {
            lookupInput_.pop_back();
        }
    } else if (codepoint == 13 || codepoint == 10) {
        performLookup();
    } else if (codepoint >= 32 && codepoint < 127 && lookupInput_.size() < 70) {
        lookupInput_.push_back(static_cast<char>(codepoint));
    }
}

// Advances the simulation by one tick.
void Visualizer::nextTick() { simulation_.step(); }

// Parses the lookup box as "name, age, dob" and searches both B-Trees.
void Visualizer::performLookup() {
    std::vector<std::string> fields;
    std::stringstream stream(lookupInput_);
    std::string field;
    while (std::getline(stream, field, ',')) {
        fields.push_back(trimText(field));
    }

    int age = 0;
    bool valid = fields.size() == 3;
    if (valid) {
        try {
            age = std::stoi(fields[1]);
        } catch (const std::exception&) {
            valid = false;
        }
    }
    if (!valid) {
        lookupResult_ = "Format: name, age, dob\nExample: Maria Lopez, 34, 1992-03-15";
        return;
    }

    const Hospital& hospital = simulation_.hospital();
    std::ostringstream out;
    bool found = false;

    Patient* patient = hospital.findPatient(PatientKey(fields[0], age, fields[2]));
    if (patient != nullptr) {
        found = true;
        out << "PATIENT  " << patient->getName() << ", age " << patient->getAge() << ", dob "
            << patient->getDob() << "\n"
            << "  condition " << patient->getCondition() << "/10, status: " << patient->statusString()
            << ", arrived t" << patient->getArrivalTime() << "\n";
        if (patient->getAssignedDoctor() != nullptr) {
            out << "  seen by Dr. " << patient->getAssignedDoctor()->getName() << "\n";
        }
    }

    Doctor* doctor = hospital.findDoctor(DoctorKey(fields[0], age, fields[2]));
    if (doctor != nullptr) {
        found = true;
        out << "DOCTOR  " << doctor->getName() << ", age " << doctor->getAge() << ", dob "
            << doctor->getDob() << "\n"
            << "  skill " << doctor->getSkill() << "/10, shift " << doctor->shiftString() << "\n";
    }

    if (!found) {
        out << "No patient or doctor matches that name, age, and dob.\n"
            << "(Patients only exist after they have arrived.)";
    }
    lookupResult_ = out.str();
}

// Clears the window and draws the current frame.
void Visualizer::draw() {
    window_.clear(BACKGROUND);
    drawHeader();
    switch (tab_) {
        case Tab::Waiting: drawWaitingTab(); break;
        case Tab::Doctors: drawDoctorsTab(); break;
        case Tab::Lookup: drawLookupTab(); break;
    }
    drawLog();
    window_.display();
}

// Draws the title, clock, summary counts, tab buttons, and Next Tick button.
void Visualizer::drawHeader() {
    const Hospital& hospital = simulation_.hospital();
    int now = simulation_.getTime();

    std::size_t busy = 0;
    for (const Doctor* doctor : hospital.allDoctors()) {
        if (doctor->isBusy()) {
            ++busy;
        }
    }

    drawText("Hospital Simulation", 20.f, 12.f, 26, TEXT_MAIN);

    std::ostringstream stats;
    stats << "Tick " << now << " (day " << (now / Doctor::TICKS_PER_DAY + 1) << ", "
          << (now % Doctor::TICKS_PER_DAY) << ":00)   Waiting " << hospital.waitingCount()
          << "   Being seen " << busy << "   Discharged " << hospital.dischargedPatients().size()
          << "   Not yet arrived " << simulation_.pendingArrivals();
    if (simulation_.isFinished()) {
        stats << "   FINISHED";
    }
    drawText(stats.str(), 20.f, 48.f, 15, TEXT_DIM);

    const char* labels[3] = {"Waiting", "Doctors", "Lookup"};
    const Tab tabs[3] = {Tab::Waiting, Tab::Doctors, Tab::Lookup};
    for (int i = 0; i < 3; ++i) {
        drawButton(tabButtons_[i], labels[i], tab_ == tabs[i]);
    }
    drawButton(nextButton_, "Next Tick  >", false);
}

// Draws the waiting patients in priority order.
void Visualizer::drawWaitingTab() {
    int now = simulation_.getTime();
    std::vector<Patient*> waiting = simulation_.hospital().waitingPatients();

    drawText("Waiting patients (highest priority first)", 20.f, 130.f, 18, TEXT_MAIN);
    if (waiting.empty()) {
        drawText("Nobody is waiting.", 20.f, LIST_TOP, 16, TEXT_DIM);
        return;
    }

    for (std::size_t i = 0; i < waiting.size() && i < MAX_ROWS; ++i) {
        const Patient* p = waiting[i];
        float y = LIST_TOP + ROW_HEIGHT * static_cast<float>(i);

        sf::RectangleShape bar(sf::Vector2f(14.f, 20.f));
        bar.setPosition(sf::Vector2f(20.f, y + 2.f));
        bar.setFillColor(conditionColor(p->getCondition()));
        window_.draw(bar);

        std::ostringstream row;
        row << "#" << (i + 1) << "  " << p->getName() << "   age " << p->getAge() << "   condition "
            << p->getCondition() << "/10   waited " << p->waitingTime(now) << " ticks   (worsens every "
            << p->getTimeLimit() << ")";
        drawText(row.str(), 46.f, y, 16, p->isCritical() ? sf::Color(255, 120, 120) : TEXT_MAIN);
    }
    if (waiting.size() > MAX_ROWS) {
        std::ostringstream more;
        more << "... and " << (waiting.size() - MAX_ROWS) << " more";
        drawText(more.str(), 46.f, LIST_TOP + ROW_HEIGHT * static_cast<float>(MAX_ROWS), 16, TEXT_DIM);
    }
}

// Draws each doctor with shift, skill, and current patient.
void Visualizer::drawDoctorsTab() {
    int now = simulation_.getTime();
    std::vector<Doctor*> doctors = simulation_.hospital().allDoctors();

    drawText("Doctors", 20.f, 130.f, 18, TEXT_MAIN);
    for (std::size_t i = 0; i < doctors.size() && i < MAX_ROWS; ++i) {
        const Doctor* d = doctors[i];
        float y = LIST_TOP + ROW_HEIGHT * static_cast<float>(i);

        sf::Color dot = d->isBusy() ? sf::Color(230, 170, 60)
                        : d->isOnShift(now) ? sf::Color(80, 200, 110)
                                            : sf::Color(110, 114, 126);
        sf::RectangleShape marker(sf::Vector2f(14.f, 20.f));
        marker.setPosition(sf::Vector2f(20.f, y + 2.f));
        marker.setFillColor(dot);
        window_.draw(marker);

        std::ostringstream row;
        row << "Dr. " << d->getName() << "   skill " << d->getSkill() << "   shift " << d->shiftString()
            << "   ";
        if (d->isBusy()) {
            row << "treating " << d->getCurrentPatient()->getName() << " (condition "
                << d->getCurrentPatient()->getCondition() << ", free at t" << d->getBusyUntil() << ")";
        } else if (d->isOnShift(now)) {
            row << "available";
        } else {
            row << "off shift";
        }
        drawText(row.str(), 46.f, y, 16, d->isOnShift(now) || d->isBusy() ? TEXT_MAIN : TEXT_DIM);
    }
    if (doctors.size() > MAX_ROWS) {
        std::ostringstream more;
        more << "... and " << (doctors.size() - MAX_ROWS) << " more";
        drawText(more.str(), 46.f, LIST_TOP + ROW_HEIGHT * static_cast<float>(MAX_ROWS), 16, TEXT_DIM);
    }
}

// Draws the lookup box and the result of the last search.
void Visualizer::drawLookupTab() {
    drawText("Look up a patient or doctor in the B-Trees", 20.f, 130.f, 18, TEXT_MAIN);
    drawText("Type: name, age, dob   then press Enter", 20.f, 158.f, 14, TEXT_DIM);

    sf::RectangleShape box(sf::Vector2f(700.f, 36.f));
    box.setPosition(sf::Vector2f(20.f, 184.f));
    box.setFillColor(PANEL);
    box.setOutlineThickness(1.f);
    box.setOutlineColor(ACCENT);
    window_.draw(box);
    drawText(lookupInput_ + "|", 30.f, 191.f, 17, TEXT_MAIN);

    drawText(lookupResult_, 20.f, 240.f, 16, TEXT_MAIN);
}

// Draws the event log from the most recent tick.
void Visualizer::drawLog() {
    sf::RectangleShape panel(sf::Vector2f(static_cast<float>(WINDOW_WIDTH) - 40.f, 150.f));
    panel.setPosition(sf::Vector2f(20.f, 540.f));
    panel.setFillColor(PANEL);
    window_.draw(panel);

    drawText("Events this tick", 30.f, 546.f, 14, TEXT_DIM);
    const std::vector<std::string>& log = simulation_.getLog();
    if (log.empty()) {
        drawText("Press Next Tick (or the Right arrow key) to advance time.", 30.f, 572.f, 14, TEXT_DIM);
        return;
    }
    const std::size_t shown = 7;
    std::size_t start = log.size() > shown ? log.size() - shown : 0;
    for (std::size_t i = start; i < log.size(); ++i) {
        drawText(log[i], 30.f, 568.f + 18.f * static_cast<float>(i - start), 14, TEXT_MAIN);
    }
}

// Draws a line of text at the given position.
void Visualizer::drawText(const std::string& text, float x, float y, unsigned size, sf::Color color) {
    sf::Text drawable = makeText(font_, text, size);
    drawable.setPosition(sf::Vector2f(x, y));
    drawable.setFillColor(color);
    window_.draw(drawable);
}

// Draws a labeled button, highlighted when active.
void Visualizer::drawButton(const sf::FloatRect& rect, const std::string& label, bool active) {
    sf::RectangleShape shape(sf::Vector2f(rectWidth(rect), rectHeight(rect)));
    shape.setPosition(sf::Vector2f(rectLeft(rect), rectTop(rect)));
    shape.setFillColor(active ? ACCENT : BUTTON);
    window_.draw(shape);

    sf::Text text = makeText(font_, label, 16);
    sf::FloatRect bounds = text.getLocalBounds();
    text.setPosition(sf::Vector2f(
        rectLeft(rect) + (rectWidth(rect) - rectWidth(bounds)) / 2.f - rectLeft(bounds),
        rectTop(rect) + (rectHeight(rect) - rectHeight(bounds)) / 2.f - rectTop(bounds)));
    text.setFillColor(TEXT_MAIN);
    window_.draw(text);
}

// Maps a condition level from 0 to 10 to a green-to-red color.
sf::Color Visualizer::conditionColor(int condition) {
    int level = std::clamp(condition, 0, 10);
    float t = static_cast<float>(level) / 10.f;
    return sf::Color(static_cast<std::uint8_t>(60.f + 170.f * t),
                     static_cast<std::uint8_t>(200.f - 150.f * t), 70);
}