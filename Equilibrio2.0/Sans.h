#pragma once
#include "NPC.h"
#include "Protagonista.h"
#include <string>

class Sans : public NPC {
private:

    bool sansvisible;

public:
    Sans(std::string t, int x, int y, Bitmap^ bmp_sans)
        : NPC(x, y,t, bmp_sans) {
        sansvisible = true;
    }

    ~Sans() {}

    void colision(Protagonista* player, Form^ form) {
        Rectangle zonacolision = Rectangle(x, 0, W * 0.4, form->ClientSize.Height);
        if (player->getColision().IntersectsWith(zonacolision))
        player->setX(player->getX() - 20);
    }

    // Mostrar u ocultar mensaje en un Label pasado como parámetro
    Keys darmensaje(Keys e, Protagonista* player, System::Windows::Forms::Label^ lbl, System::Windows::Forms::Form^ form) {
        Rectangle zonainteraccion = Rectangle(x - W * 0.4, 0, W * 0.8, form->ClientSize.Height);
        if (e == Keys::E && player->getColision().IntersectsWith(zonainteraccion)) {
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
                sansvisible = false;
                return Keys::L; // retornar L al cerrar el mensaje
            }
        }
        return e; // si no pasa nada, retorna la tecla original
    }

    Keys darencuesta(Keys e, Protagonista* player, System::Windows::Forms::Label^ lbl,
        System::Windows::Forms::Form^ form, Keys respuestaCorrecta) {
        Rectangle zonainteraccion = Rectangle(x - W*0.4, 0, W * 0.8, form->ClientSize.Height);


        if ((e == Keys::E || e == Keys::A || e == Keys::B || e == Keys::C) && player->getColision().IntersectsWith(zonainteraccion)) {
            {
            if (!visible) {
                // Mostrar la pregunta
                lbl->Text = gcnew System::String(mensaje.c_str());
                lbl->Font = gcnew System::Drawing::Font("Arial", 16, System::Drawing::FontStyle::Bold);
                lbl->ForeColor = System::Drawing::Color::Black;
                lbl->BackColor = System::Drawing::Color::Peru;
                lbl->TextAlign = System::Drawing::ContentAlignment::MiddleCenter;
                lbl->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;

                // Centrar en el formulario
                lbl->AutoSize = true;
                lbl->Left = (form->ClientSize.Width - lbl->PreferredWidth) / 2;
                lbl->Top = (form->ClientSize.Height - lbl->PreferredHeight) / 2;

                lbl->Visible = true;
                visible = true;
                return Keys::L;
            }
            else {
                // Evaluar respuesta
                    if (e == respuestaCorrecta) {
                        lbl->Text = "Correcto";
                        lbl->Visible = false; // desaparece
                        visible = false;
                        sansvisible = false;
                        return Keys::L;
                    }
                }
            }
        }
        return e; // si no pasa nada, retorna la tecla original
    }

    bool getSansVisible() { return sansvisible; }

};