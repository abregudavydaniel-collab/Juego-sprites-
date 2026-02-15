#pragma once
#include "Estructura.h"
#include "Protagonista.h"
class ArbolManzana :public Estructura
{
private:
	int poder_curativo;
public:
	ArbolManzana(int x, int y, Bitmap^ bmp_arbolmanzana) :Estructura(x, y, bmp_arbolmanzana)
	{
		poder_curativo = 2;
	}

	~ArbolManzana()
	{
	}

	void curar(Protagonista* player) {
		if (player->getColision().IntersectsWith(this->getColision())) {
			player->curar(poder_curativo);
		}
	}
};