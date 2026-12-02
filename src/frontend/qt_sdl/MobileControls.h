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

#ifndef MOBILECONTROLS_H
#define MOBILECONTROLS_H

#include <QWidget>
#include <QVector>

#include "EmuInstance.h"

class QToolButton;
class QGridLayout;

class MobileControls : public QWidget
{
public:
    explicit MobileControls(EmuInstance* instance, QWidget* parent = nullptr);
    ~MobileControls() override;

    void releaseAll();

private:
    QToolButton* addButton(const QString& label, VirtualButton button, QGridLayout* layout,
                           int row, int column);

    EmuInstance* emuInstance;
    QVector<QToolButton*> buttons;
};

#endif
