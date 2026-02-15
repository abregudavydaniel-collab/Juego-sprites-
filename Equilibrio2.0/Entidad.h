#pragma once
using namespace std;
using namespace System;
using namespace System::Drawing;
using namespace System::Windows::Forms;
#include <stdlib.h>

class Entidad
{
protected:
	int x, y, dx, dy, indiceW, indiceH, W, H;
public:
	Entidad(int x, int y, int dx, int dy, int indiceW, int indiceH,int W, int H){
		this->x = x;
		this->y = y;
		this->dx = dx;
		this->dy = dy;
		this->indiceW = indiceW;
		this->indiceH = indiceH;
		this->W = W;
		this->H = H;
	}
	~Entidad(){}

	virtual void mostrar(Graphics^gr,Bitmap^bmp) {
		Rectangle porcion = Rectangle(W * indiceW, H * indiceH, W, H);
		Rectangle zoom = getColision();
		gr->DrawImage(bmp, zoom, porcion, GraphicsUnit::Pixel);
	}
	virtual void mover() {}
	
	// Getters
	int getX() const { return x; }
	int getY() const { return y; }
	int getDx() const { return dx; }
	int getDy() const { return dy; }
	int getIndiceW() const { return indiceW; }
	int getIndiceH() const { return indiceH; }
	int getW() const { return W; }
	int getH() const { return H; }
	virtual System::Drawing::Rectangle getColision() {
		Rectangle colision = Rectangle(x, y, W, H);
		return colision;
	}

	// Setters
	void setX(int x) { this->x = x; }
	void setY(int y) { this->y = y; }
	void setDx(int dx) { this->dx = dx; }
	void setDy(int dy) { this->dy = dy; }
	void setIndiceW(int indiceW) { this->indiceW = indiceW; }
	void setIndiceH(int indiceH) { this->indiceH = indiceH; }
	void setW(int W) { this->W = W; }
	void setH(int H) { this->H = H; }

};
