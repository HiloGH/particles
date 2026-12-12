#include "Engine.h"

#include <cstdlib>
#include <ctime>
#include <iostream>

using namespace sf;
using namespace std;

Engine::Engine() 
{
    srand(time(0));
    m_Window.create(VideoMode::getDesktopMode(), "Particles");
}

void Engine::run() 
{
    Clock clock;
    cout << "Starting Particle unit tests..." << endl;
    Particle p(m_Window, 4, { (int)m_Window.getSize().x / 2, (int)m_Window.getSize().y / 2 });
    p.unitTests();
    cout << "Unit tests complete.  Starting engine..." << endl;
    while (m_Window.isOpen()) 
    {
        Time dt = clock.restart();
        float dtAsSeconds = dt.asSeconds();
        input();
        update(dtAsSeconds);
        draw();
    }
}

void Engine::input()
{
    Event event;
    while (m_Window.pollEvent(event))
    {
        if (event.type == Event::Closed)
        {
            m_Window.close();
        }

        if (event.type == Event::KeyPressed)
        {
            if (event.key.code == Keyboard::Escape)
            {
                m_Window.close();
            }
        }
        if (event.type == Event::MouseButtonPressed)
        {
            if (event.mouseButton.button == Mouse::Left)
            {
                Vector2i clickPos(event.mouseButton.x, event.mouseButton.y);
                for (int i = 0; i < 5; ++i)
                {
                    int numPoints = 25 + (rand() % 26);
                    Particle p(m_Window, numPoints, clickPos);
                    m_particles.emplace_back(p);
                }
            }
        }
    }
}
 
void Engine::update(float dtAsSeconds) 
{
    for (auto it = m_particles.begin(); it != m_particles.end();) 
    {
        if (it->getTTL() > 0.0) 
        {
            it->update(dtAsSeconds);
            it++;
        }
        else 
        {
            it = m_particles.erase(it);
        }
    }
}

void Engine::draw() 
{
    m_Window.clear();
    for (int i = 0; i < static_cast<int>(m_particles.size()); i++) 
    {
        m_Window.draw(m_particles[i]);
    }
    m_Window.display();
}