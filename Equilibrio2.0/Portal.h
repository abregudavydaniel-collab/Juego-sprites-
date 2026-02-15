#pragma once
#include "Protagonista.h";
using namespace std;
using namespace System;
using namespace System::Drawing;
using namespace System::Windows::Forms;

class Portal
{
private:
	int x, y, indiceW, indiceH, W, H, tpx, tpy;
	bool activado;
public:
	Portal(Bitmap^ bmp_portal, int x, int y,int tpx,int tpy){
		this->x = x;
		this->y = y;
		W = bmp_portal->Width / 4;
		H = bmp_portal->Height / 2;
		indiceH = 1;
		indiceW = 0;
		this->tpx = tpx;
		this->tpy = tpy;
		activado = 1;
	}
	~Portal(){}
	void mostrar(Graphics^ gr, Bitmap^ bmp) {
		Rectangle porcion = Rectangle(W * indiceW, H * indiceH, W, H);
		Rectangle zoom = getColision();///
		gr->DrawImage(bmp, zoom, porcion, GraphicsUnit::Pixel);
	}
	void mover() {
		if (activado) {
			indiceH = 1;
			indiceW++;
			if (indiceW > 3)indiceW = 0;
		}
		else {
			indiceH = 0;
			indiceW++;
			if (indiceW > 3)indiceW = 0;
		}
	}
	virtual System::Drawing::Rectangle getColision() {
		Rectangle colision = Rectangle(x, y, W*0.6, H*0.6);///
		return colision;
	}
	bool Teletransportar(Keys e, Protagonista* player, Timer^ tmr_origen, Timer^ tmr_destino) {
		if (e == Keys::E && player->getColision().IntersectsWith(this->getColision())) {
			player->setX(tpx);
			player->setY(tpy);
			tmr_origen->Enabled = false;
			tmr_destino->Enabled = true;
			return true; // teletransporte realizado
		}
		return false;
	}



};
