#pragma once
#include<vector>
#include<SDL.h>
#include "point.h"
namespace snake {

	enum direction{
		UP, 
		RIGHT,
		LEFT,
		DOWN
};

class snake {
public:
	point m_p;
	int m_size; 
	std::vector<SDL_Rect> m_body;
	direction m_direction;
	direction m_next_direction;

public:
	snake(point p, int size) : m_p(p), m_size(size), m_direction(direction::RIGHT) , m_next_direction(direction::RIGHT){
		m_body.push_back(SDL_Rect{ p.x,p.y,m_size,m_size });
	};
	void move();
	void grow();
};

}