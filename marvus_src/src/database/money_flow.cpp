//==============================================================================
// Author     : riyufuchi
// Created on : 2026-10-04
// Last edit  : 2026-12-16
// Copyright  : Copyright (c) 2026, riyufuchi
//==============================================================================
#include "money_flow.h"

marvus::MoneyFlow::MoneyFlow() : marvus::MoneyFlow(1, 1, 0, "2000-12-31")
{
}

marvus::MoneyFlow::MoneyFlow(int entity_id, int category_id, int value, const QString& date) : marvus::MoneyFlow(0, entity_id, category_id, value, date)
{
}

marvus::MoneyFlow::MoneyFlow(int id, int entity_id, int category_id, int value, const QString& date) : id(id), entity_id(entity_id), category_id(category_id), value(value), date(date)
{

}

void marvus::MoneyFlow::set_id(int id)
{
	this->id = id;
}

void marvus::MoneyFlow::set_entity_id(int entity_id)
{
	this->entity_id = entity_id;
}

void marvus::MoneyFlow::set_category_id(int category_id)
{
	this->category_id = category_id;
}

void marvus::MoneyFlow::set_value(int value)
{
	this->value = value;
}

void marvus::MoneyFlow::set_date(const QString& date)
{
	this->date = date;
}

int marvus::MoneyFlow::get_id() const
{
	return id;
}

int marvus::MoneyFlow::get_entity_id() const
{
	return entity_id;
}

int marvus::MoneyFlow::get_category_id() const
{
	return category_id;
}

int  marvus::MoneyFlow::get_value() const
{
	return value;
}

const QString& marvus::MoneyFlow::get_date() const
{
	return date;
}

