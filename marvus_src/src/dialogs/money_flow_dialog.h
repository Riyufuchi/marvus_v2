//==============================================================================
// Author     : riyufuchi
// Created on : 2026-10-20
// Last edit  : 2026-12-09
// Copyright  : Copyright (c) 2026, riyufuchi
//==============================================================================
#ifndef MONEY_FLOW_DIALOG_H
#define MONEY_FLOW_DIALOG_H

#include <QDialog>
//
#include "../database/enum_entity.h"
#include "../database/money_flow.h"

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
	void fill_date_edit(const QString& date = "");
	void fill_value_edit(int value = 0);
	//
	void obtain_result(marvus::MoneyFlow& data);

private:
	Ui::MoneyFlowDialog *ui;
};

#endif // MONEY_FLOW_DIALOG_H
