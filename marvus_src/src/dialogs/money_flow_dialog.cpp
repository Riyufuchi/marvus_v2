//==============================================================================
// Author     : riyufuchi
// Created on : 2026-10-20
// Last edit  : 2026-10-31
// Copyright  : Copyright (c) 2026, riyufuchi
//==============================================================================
#include "money_flow_dialog.h"
#include "ui_money_flow_dialog.h"

MoneyFlowDialog::MoneyFlowDialog(QWidget *parent) :
	QDialog(parent),
	ui(new Ui::MoneyFlowDialog)
{
	ui->setupUi(this);
}

MoneyFlowDialog::~MoneyFlowDialog()
{
	delete ui;
}

void MoneyFlowDialog::fill_entity_combobox(const QList<marvus::EnumItem>& data)
{
	for (const auto& item : data)
	{
		ui->entity_comboBox->addItem(
			item.name,
			item.id
		);
	}
}

void MoneyFlowDialog::fill_category_combobox(const QList<marvus::EnumItem>& data)
{
	for (const auto& item : data)
	{
		ui->category_comboBox->addItem(
			item.name,
			item.id
		);
	}
}
