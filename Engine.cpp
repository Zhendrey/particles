#include "Engine.h"
#include <cstdlib>

Engine::Engine()
{
	m_Window.create(VideoMode::getDesktopMode(), "Particles");
}

void Engine::run()
{
	Clock clock;
	cout << "Starting Particle unit tests..." << endl;
	
    Particle p(m_Window, 4, { (int)m_Window.getSize().x / 2, (int)m_Window.getSize().y / 2 });
	
    p.unitTests();
	
    cout << "Unit tests complete.  Starting engine..." << endl;

	while(m_Window.isOpen())
		{
			Time dt = clock.restart();
			double dtSeconds = dt.asSeconds();

			input();
			update(dtSeconds);
			draw();
		}
}

void Engine::input()
{
	Event event;

	while(m_Window.pollEvent(event))
		{
			if(event.type == Event::Closed)
			{
				m_Window.close();
			}
			if (event.type == Event::KeyPressed && event.key.code == Keyboard::Escape)
			{
				m_Window.close();
			}

			if (event.type == Event::MouseButtonPressed && event.mouseButton.button == Mouse::Left)
			{
				Vector2i mousePosition(event.mouseButton.x, event.mouseButton.y);

				for(int i = 0; i < 6; i++)
					{
						int numPoints = rand() % 26 + 25;
						m_particles.emplace_back(m_Window, numPoints, mousePosition);
					}
			}
			if (event.type == Event::MouseMoved)
			{
    			Vector2i mousePosition(event.mouseMove.x, event.mouseMove.y);
    			int numPoints = 25 + rand() % 26;
			    m_particles.emplace_back(m_Window, numPoints, mousePosition);
			}
		}
}

void Engine::update(float dtAsSeconds)
{
	for (auto p = m_particles.begin(); p != m_particles.end();)
	{
		if (p->getTTL() > 0)
		{
			p->update(dtAsSeconds);
			++p;
		}
		else
		{
			p = m_particles.erase(p); //return the next vector element the iteration will point to after erasing the previous element
		}
	}
}

void Engine::draw()
{
	m_Window.clear();
	for (Particle& p : m_particles)
	{
		m_Window.draw(p);
	}
	m_Window.display();
}
