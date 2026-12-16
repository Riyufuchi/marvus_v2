//==============================================================================
// Author     : riyufuchi
// Created on : 2026-10-04
// Last edit  : 2026-12-16
// Copyright  : Copyright (c) 2026, riyufuchi
//==============================================================================
#ifndef MONEY_FLOW_H
#define MONEY_FLOW_H

#include <QString>

namespace marvus
{

class MoneyFlow
{
private:
	int id, entity_id, category_id;
	int value;
	QString date;
public:
	MoneyFlow();
	MoneyFlow(int entity_id, int category_id, int value, const QString& date);
	MoneyFlow(int id, int entity_id, int category_id, int value, const QString& date);
	//
	void set_id(int id);
	void set_entity_id(int entity_id);
	void set_category_id(int category_id);
	void set_value(int value);
	void set_date(const QString& date);
	//
	int get_id() const;
	int get_entity_id() const;
	int get_category_id() const;
	int get_value() const;
	const QString& get_date() const;
};

}
#endif // MONEY_FLOW_H
