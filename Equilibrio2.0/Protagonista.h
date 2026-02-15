#pragma once
#include "Entidad.h"

class Protagonista:public Entidad
{
private:
	Keys direccion;
	int estilo; //1normal-2hacha-3objetoganador
	int vida;
	int vidaMax;
	int danio = 0;
	bool obthachaequipada;
	bool obtobjetoganadorequipada;

public:
	Protagonista(int x, int y, Bitmap^ bmp_protagonista)
		:Entidad(x, y, 5, 5, 0, 0, bmp_protagonista->Width / 4, bmp_protagonista->Height / 4){
		estilo = 1;
		vida = 100;
		vidaMax = 100;
		obthachaequipada = false;
		obtobjetoganadorequipada = false;
	}

	~Protagonista(){}
	void mostrar(Graphics^ gr, Bitmap^ bmp1,Bitmap^bmp2,Bitmap^ bmp3) {
		switch (estilo) {
		case 1: {
			Rectangle porcion = Rectangle(W * indiceW, H * indiceH, W, H);
			Rectangle zoom = getColision();
			gr->DrawImage(bmp1, zoom, porcion, GraphicsUnit::Pixel);
		}
			break;
		case 2: {
			Rectangle porcion = Rectangle(W * indiceW, H * indiceH, W, H);
			Rectangle zoom = getColision();
			gr->DrawImage(bmp2, zoom, porcion, GraphicsUnit::Pixel);
		}
			break;
		case 3: {
			Rectangle porcion = Rectangle(W * indiceW, H * indiceH, W, H);
			Rectangle zoom = getColision();
			gr->DrawImage(bmp3, zoom, porcion, GraphicsUnit::Pixel);
		}
			break;
		}
	}
	void mover(Graphics^gr,Keys k) {
		switch (k) {
		case Keys::Up:
			indiceH = 3;
			indiceW++;
			if (indiceW > 3)indiceW = 0;
			if (0 <= y - dy && y + H*0.8 - dy <= gr->VisibleClipBounds.Height) { y -= dy; }
			break;
		case Keys::Down:
			indiceH = 0;
			indiceW++;
			if (indiceW > 3)indiceW = 0;
			if (0 <= y + dy && y + H*0.8 + dy <= gr->VisibleClipBounds.Height) { y += dy; }
			break;
		case Keys::Left:
			indiceH = 1;
			indiceW++;
			if (indiceW > 3)indiceW = 0;
			if (0 <= x - dx && x - dx + W*0.8 <= gr->VisibleClipBounds.Width) { x -= dx; }
			break;
		case Keys::Right:
			indiceH = 2;
			indiceW++;
			if (indiceW > 3)indiceW = 0;
			if (0 <= x + dx && x + W*0.8 + dx <= gr->VisibleClipBounds.Width) { x += dx; }
			break;
		}
	}

	Rectangle getColision() {
		Rectangle colision = Rectangle(x, y, W * 0.8, H * 0.8);
		return colision;
	}

	void setEstilo(Keys e) {
		switch (e) {
		case Keys::D1: {
			estilo = 1;
			danio = 0;
		}
			break;
		case Keys::D2: {
			if (obthachaequipada) {
				estilo = 2;
				danio = 10;
			}
			else {
				estilo = 1;
				danio = 0;
			}
		}
			break;
		case Keys::D3: {
			if (obtobjetoganadorequipada) {
				estilo = 3;
				danio = 0;
			}
			else{ 
				estilo = 1;
				danio = 0;
			}
		}
			break;
		default:
			break;
		}
	
	}
	// --- Setter ---
	void setDanio(int valor) {
		danio = valor;
	}

	// --- Getter ---
	int getDanio() const {
		return danio;
	}


	// --- Métodos de vida ---UWU
	int getVida() { return vida; }
	int getVidaMax() { return vidaMax; }

	void recibirDanio(int cantidad) {
		vida -= cantidad;
		if (vida < 0) vida = 0;
	}

	void curar(int cantidad) {
		vida += cantidad;
		if (vida > vidaMax) vida = vidaMax;
	}

	// Setter y Getter para obthachaequipada
	void setObthachaEquipada(bool valor) {
		obthachaequipada = valor;
	}

	bool getObthachaEquipada() const {
		return obthachaequipada;
	}

	// Setter y Getter para obtobjetoganadoreuipada
	void setObtObjetoGanadorEuipada(bool valor) {
		obtobjetoganadorequipada = valor;
	}

	bool getObtObjetoGanadorEuipada() const {
		return obtobjetoganadorequipada;
	}

};
