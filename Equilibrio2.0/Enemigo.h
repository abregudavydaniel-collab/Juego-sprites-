#pragma once
#include<iostream>
using namespace System;
using namespace System::Drawing;
class Enemigo
{
protected:
	int x, y, dx, dy, indiceW, indiceH, W, H;
	bool visibilidad;
public:
	Enemigo(int w, int h) :W(w), H(h),
		visibilidad(true), indiceW(0), indiceH(0)
	{
	}
	Rectangle getRectangle() { return Rectangle(x, y, W, H); }
	virtual void Dibujar(Graphics^ gr, Bitmap^ bmp) = 0;
	virtual void Mover(Graphics^ gr) = 0;
	
	void setVisibildad(bool v) { visibilidad = v; }
	bool getVisibilidad() { return visibilidad; }
    // --- Setters ---
    void setX(int valor) { x = valor; }
    void setY(int valor) { y = valor; }
    void setDX(int valor) { dx = valor; }
    void setDY(int valor) { dy = valor; }
    void setIndiceW(int valor) { indiceW = valor; }
    void setIndiceH(int valor) { indiceH = valor; }
    void setW(int valor) { W = valor; }
    void setH(int valor) { H = valor; }
    void setVisibilidad(bool valor) { visibilidad = valor; }

    // --- Getters ---
    int getX() const { return x; }
    int getY() const { return y; }
    int getDX() const { return dx; }
    int getDY() const { return dy; }
    int getIndiceW() const { return indiceW; }
    int getIndiceH() const { return indiceH; }
    int getW() { return this->W; }
    int getH() { return this->H; }
    bool getVisibilidad() const { return visibilidad; }


};