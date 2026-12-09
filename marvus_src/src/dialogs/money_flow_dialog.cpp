//==============================================================================
// Author     : riyufuchi
// Created on : 2026-10-20
// Last edit  : 2026-12-09
// Copyright  : Copyright (c) 2026, riyufuchi
//==============================================================================
#include "money_flow_dialog.h"
#include "ui_money_flow_dialog.h"

MoneyFlowDialog::MoneyFlowDialog(QWidget *parent) :
	QDialog(parent),
	ui(new Ui::MoneyFlowDialog)
{
	ui->setupUi(this);
	connect(ui->ok_button, &QPushButton::clicked, this, &QDialog::accept);
	connect(ui->cancel_button, &QPushButton::clicked, this, &QDialog::reject);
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

void MoneyFlowDialog::fill_date_edit(const QString& date)
{
	if (date.isEmpty())
		ui->money_flow_dateEdit->setDate(QDate::currentDate());

	ui->money_flow_dateEdit->setCalendarPopup(true);
}

void MoneyFlowDialog::fill_value_edit(int value)
{
	ui->money_value_spinBox->setRange(INT_MIN, INT_MAX);
}

marvus::MoneyFlow* MoneyFlowDialog::get_result()
{
	marvus::MoneyFlow* a = new marvus::MoneyFlow();

	a->set_entity_id(ui->entity_comboBox->currentData().toInt());
	a->set_category_id(ui->category_comboBox->currentData().toInt());
	a->set_value(ui->money_value_spinBox->value());
	a->set_date(ui->money_flow_dateEdit->date().toString(Qt::ISODate));

	return a;
}
