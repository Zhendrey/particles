#include "Engine.h"

Engine::Engine()
{
	//m_Window.create(VideoMode::getDesktopMode());
}

Engine::update(float dtAsSeconds)
{
	for (auto p = m_particles.begin(); p != m_particles.end())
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

Engine::draw()
{
	m_Window.clear();
	for (Particle& p : m_particles)
	{
		m_Window.draw(p);
	}
	m_Window.display();
}