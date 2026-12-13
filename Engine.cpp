#include "Engine.h"
#include <SFML/System/Clock.hpp>
#include <SFML/System/Time.hpp>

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

	while (m_Window.isOpen())
	{
		Time dt = clock.restart();
		input();
		update(dt.asSeconds());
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
				Vector2i mousePos = Mouse::getPosition(m_Window);
				for (int i = 0; i < 5; i++)
				{
					int numPoints = rand() % 26 + 25;
					Particle p(m_Window, numPoints, mousePos);
					m_particles.push_back(p);
				}
			}
		}
	}

}

void Engine::update(float dtAsSeconds)
{
	for (auto part = m_particles.begin(); part != m_particles.end();)
	{
		if (part->getTTL() > 0.0)
		{
			part->update(dtAsSeconds);
			part++;
		}
		else
		{
			part = m_particles.erase(part);
		}
	}

}

void Engine::draw()
{
	m_Window.clear();
	for (const auto& particle : m_particles)
	{
		m_Window.draw(particle);
	}
	m_Window.display();

}