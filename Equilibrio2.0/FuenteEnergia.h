#pragma once
#include "Estructura.h"
#include "Protagonista.h"
class FuenteEnergia:public Estructura
{
private:
	int poder_curativo;
public:
	FuenteEnergia(int x, int y, Bitmap^ bmp_fuenteenergia):Estructura(x,y,bmp_fuenteenergia)
	{
		poder_curativo = 2;
	}

	~FuenteEnergia()
	{
	}

	void curar(Protagonista* player) {
		if (player->getColision().IntersectsWith(this->getColision())) {
			player->curar(poder_curativo);
		}
	}
};
