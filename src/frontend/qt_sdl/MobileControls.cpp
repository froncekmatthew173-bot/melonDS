/*
    Copyright 2026 melonDS team

    This file is part of melonDS.

    melonDS is free software: you can redistribute it and/or modify it under
    the terms of the GNU General Public License as published by the Free
    Software Foundation, either version 3 of the License, or (at your option)
    any later version.

    melonDS is distributed in the hope that it will be useful, but WITHOUT ANY
    WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS
    FOR A PARTICULAR PURPOSE. See the GNU General Public License for more
    details.

    You should have received a copy of the GNU General Public License along
    with melonDS. If not, see http://www.gnu.org/licenses/.
*/

#include "MobileControls.h"

#include <QApplication>
#include <QGridLayout>
#include <QHBoxLayout>
#include <QToolButton>
#include <QVBoxLayout>

MobileControls::MobileControls(EmuInstance* instance, QWidget* parent)
    : QWidget(parent), emuInstance(instance)
{
    auto* controlsLayout = new QHBoxLayout(this);
    controlsLayout->setContentsMargins(8, 4, 8, 8);
    controlsLayout->setSpacing(8);

    auto* leftLayout = new QVBoxLayout;
    auto* shoulderLayout = new QGridLayout;
    shoulderLayout->setSpacing(4);
    addButton("L", VirtualButton::L, shoulderLayout, 0, 0);
    leftLayout->addLayout(shoulderLayout);

    auto* dpadLayout = new QGridLayout;
    dpadLayout->setSpacing(4);
    addButton("^", VirtualButton::Up, dpadLayout, 0, 1);
    addButton("<", VirtualButton::Left, dpadLayout, 1, 0);
    addButton(">", VirtualButton::Right, dpadLayout, 1, 2);
    addButton("v", VirtualButton::Down, dpadLayout, 2, 1);
    leftLayout->addLayout(dpadLayout);
    controlsLayout->addLayout(leftLayout);

    auto* centerLayout = new QVBoxLayout;
    centerLayout->addStretch();
    auto* centerButtons = new QGridLayout;
    centerButtons->setSpacing(4);
    addButton("Select", VirtualButton::Select, centerButtons, 0, 0);
    addButton("Start", VirtualButton::Start, centerButtons, 0, 1);
    centerLayout->addLayout(centerButtons);
    centerLayout->addStretch();
    controlsLayout->addLayout(centerLayout, 1);

    auto* rightLayout = new QVBoxLayout;
    auto* rightShoulderLayout = new QGridLayout;
    rightShoulderLayout->setSpacing(4);
    addButton("R", VirtualButton::R, rightShoulderLayout, 0, 0);
    rightLayout->addLayout(rightShoulderLayout);

    auto* faceLayout = new QGridLayout;
    faceLayout->setSpacing(4);
    addButton("X", VirtualButton::X, faceLayout, 0, 1);
    addButton("Y", VirtualButton::Y, faceLayout, 1, 0);
    addButton("A", VirtualButton::A, faceLayout, 1, 2);
    addButton("B", VirtualButton::B, faceLayout, 2, 1);
    rightLayout->addLayout(faceLayout);
    controlsLayout->addLayout(rightLayout);

    setStyleSheet(
        "QToolButton {"
        "  min-width: 46px; min-height: 46px;"
        "  color: white; font-weight: bold;"
        "  background-color: rgba(49, 53, 46, 190);"
        "  border: 1px solid rgba(255, 255, 255, 100);"
        "  border-radius: 23px;"
        "}"
        "QToolButton:pressed { background-color: rgba(92, 145, 59, 230); }"
    );

    connect(qApp, &QApplication::applicationStateChanged, this,
            [this](Qt::ApplicationState state)
            {
                if (state != Qt::ApplicationActive)
                    releaseAll();
            });
}

MobileControls::~MobileControls()
{
    releaseAll();
}

QToolButton* MobileControls::addButton(const QString& label, VirtualButton button,
                                       QGridLayout* layout, int row, int column)
{
    auto* toolButton = new QToolButton(this);
    toolButton->setText(label);
    toolButton->setAutoRepeat(false);
    toolButton->setMinimumSize(46, 46);
    connect(toolButton, &QToolButton::pressed, this,
            [this, button] { emuInstance->setVirtualButton(button, true); });
    connect(toolButton, &QToolButton::released, this,
            [this, button] { emuInstance->setVirtualButton(button, false); });
    layout->addWidget(toolButton, row, column);
    buttons.append(toolButton);
    return toolButton;
}

void MobileControls::releaseAll()
{
    emuInstance->releaseVirtualButtons();
    for (QToolButton* button : buttons)
        button->setDown(false);
}
