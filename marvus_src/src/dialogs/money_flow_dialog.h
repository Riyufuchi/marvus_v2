//==============================================================================
// Author     : riyufuchi
// Created on : 2026-10-20
// Last edit  : 2026-10-31
// Copyright  : Copyright (c) 2026, riyufuchi
//==============================================================================
#ifndef MONEY_FLOW_DIALOG_H
#define MONEY_FLOW_DIALOG_H

#include <QDialog>
//
#include "../database/enum_entity.h"

namespace Ui {
class MoneyFlowDialog;
}

class MoneyFlowDialog : public QDialog
{
	Q_OBJECT

public:
	explicit MoneyFlowDialog(QWidget *parent = nullptr);
	~MoneyFlowDialog();
	//
	void fill_entity_combobox(const QList<marvus::EnumItem>& data);
	void fill_category_combobox(const QList<marvus::EnumItem>& data);

private:
	Ui::MoneyFlowDialog *ui;
};

#endif // MONEY_FLOW_DIALOG_H
