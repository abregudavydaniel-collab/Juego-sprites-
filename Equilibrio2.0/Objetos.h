#pragma once
using namespace std;
using namespace System;
using namespace System::Drawing;
using namespace System::Windows::Forms;
#include "Protagonista.h"
class Objetos
{
private:
	int x, y, W, H;
	bool objetovisible;
public:
	Objetos(int x, int y, Bitmap^ bmp_objeto) {
		this->x = x;
		this->y = y;
		this->W = bmp_objeto->Width;
		this->H = bmp_objeto->Height;
		objetovisible = true;
	}

	~Objetos()
	{
	}
	virtual Keys evaluarobtencionhacha(Keys e, Protagonista* player) {
		if (e == Keys::E && player->getColision().IntersectsWith(this->getColision())) {
			objetovisible = false;
			player->setObthachaEquipada(true);
			return Keys::L;
		}
		else
			return e;
	}
	virtual Keys evaluarobtencionganador(Keys e, Protagonista* player) {
		if (e == Keys::E && player->getColision().IntersectsWith(this->getColision())) {
			objetovisible = false;
			player->setObtObjetoGanadorEuipada(true);
			return Keys::L;
		}
		else
		return e;
	}

	virtual void mostrar(Graphics^ gr, Bitmap^ bmp_NPC) {
		Rectangle porcion = Rectangle(0, 0, W, H);
		Rectangle zoom = this->getColision();
		gr->DrawImage(bmp_NPC, zoom, porcion, GraphicsUnit::Pixel);
	}
	virtual System::Drawing::Rectangle getColision() {
		Rectangle colision = Rectangle(x, y, W * 0.2, H * 0.2);
		return colision;
	}
	// --- Setters ---
	void setX(int valor) { x = valor; }
	void setY(int valor) { y = valor; }
	void setW(int valor) { W = valor; }
	void setH(int valor) { H = valor; }
	void setObjetoVisible(bool valor) { objetovisible = valor; }

	// --- Getters ---
	int getX() const { return x; }
	int getY() const { return y; }
	int getW() const { return W; }
	int getH() const { return H; }
	bool getObjetoVisible() const { return objetovisible; }

};
