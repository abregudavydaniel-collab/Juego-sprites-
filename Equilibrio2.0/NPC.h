#pragma once
using namespace std;
using namespace System;
using namespace System::Drawing;
using namespace System::Windows::Forms;
#include "Protagonista.h"
class NPC
{
protected:
	int x, y, W, H;
    bool visible; // estado del mensaje
    string mensaje;
public:
	NPC(int x, int y,string m, Bitmap^ bmp_NPC) {
		this->x = x;
		this->y = y;
		this->W = bmp_NPC->Width;
		this->H = bmp_NPC->Height;
        visible = false;
        this->mensaje = m;
	};
	~NPC() {};

	virtual void mostrar(Graphics^ gr, Bitmap^ bmp_NPC) {
		Rectangle porcion = Rectangle(0, 0, W, H);
		Rectangle zoom = this->getColision();
		gr->DrawImage(bmp_NPC, zoom, porcion, GraphicsUnit::Pixel);
	}

    // Mostrar u ocultar mensaje en un Label pasado como parámetro
    Keys darmensaje(Keys e, Protagonista* player, System::Windows::Forms::Label^ lbl, System::Windows::Forms::Form^ form) {
        if (e == Keys::E && player->getColision().IntersectsWith(this->getColision())) {
            if (!visible) {
                // Configurar Label
                lbl->Text = gcnew System::String(mensaje.c_str());
                lbl->Font = gcnew System::Drawing::Font("Arial", 16, System::Drawing::FontStyle::Bold);
                lbl->ForeColor = System::Drawing::Color::Black;
                lbl->BackColor = System::Drawing::Color::Peru;
                lbl->TextAlign = System::Drawing::ContentAlignment::MiddleCenter;

                // Marquito (borde)
                lbl->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
                // También puedes usar Fixed3D para un borde más profundo:
                // lbl->BorderStyle = System::Windows::Forms::BorderStyle::Fixed3D;

                // Centrar en el formulario
                lbl->AutoSize = true; // ajusta tamaño al texto
                lbl->Left = (form->ClientSize.Width - lbl->PreferredWidth) / 2;
                lbl->Top = (form->ClientSize.Height - lbl->PreferredHeight) / 2;

                lbl->Visible = true;
                visible = true;
                return Keys::L;
            }
            else {
                lbl->Visible = false;
                visible = false;
                return Keys::L; // retornar L al cerrar el mensaje
            }
        }
        return e; // si no pasa nada, retorna la tecla original
    }

	virtual System::Drawing::Rectangle getColision() {
		Rectangle colision = Rectangle(x, y, W * 0.4, H * 0.4);
		return colision;
	}
	bool Colision(Protagonista* player) {
		if (player->getColision().IntersectsWith(this->getColision()));
	}
};