#include"snake.h"

namespace snake {


	void snake::move(){
		switch (m_direction) {
		case direction::UP:
			m_p.y -= m_size;
			break;
		case direction::RIGHT:
			m_p.x += m_size;
			break;
		case direction::DOWN:
			m_p.y += m_size;
			break;
		case direction::LEFT:
			m_p.x -= m_size;
			break;
		}

		for (int i = m_body.size()-1; i > 0; i--) {
			m_body[i].x = m_body[i - 1].x;
			m_body[i].y = m_body[i - 1].y;
		}

		m_body[0].x = m_p.x;
		m_body[0].y = m_p.y;

		

	}

	void snake::grow() {
		m_body.push_back(
			SDL_Rect{ m_body[m_body.size()-1].x, m_body[m_body.size()-1].y , m_size,m_size }
		);
	}


}