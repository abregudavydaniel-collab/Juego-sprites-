#pragma once
using namespace std;
using namespace System;
using namespace System::Drawing;
using namespace System::Windows::Forms;
#include "Protagonista.h"
class Estructura
{
protected:
	int x, y, W, H;
public:
	Estructura(int x, int y,Bitmap^bmp_estructura) {
		this->x = x;
		this->y = y;
		this->W = bmp_estructura->Width;
		this->H = bmp_estructura->Height;
	};
	~Estructura() {};

	virtual void mostrar(Graphics^ gr, Bitmap^ bmp) {
		Rectangle porcion = Rectangle(0, 0, W, H);
		Rectangle zoom = getColision();
		gr->DrawImage(bmp, zoom, porcion, GraphicsUnit::Pixel);
	}
	virtual System::Drawing::Rectangle getColision() {
		Rectangle colision = Rectangle(x, y, W*0.4, H*0.4);
		return colision;
	}
	bool Colision(Protagonista* player) {
		if (player->getColision().IntersectsWith(this->getColision()));
	}
};

