//==============================================================================
// Author     : riyufuchi
// Created on : 2026-04-28
// Last edit  : 2026-11-06
// Copyright  : Copyright (c) 2026, riyufuchi
//==============================================================================
#ifndef DATABASE_H
#define DATABASE_H

#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlError>
#include <QSqlTableModel>
#include <QJsonObject>
// Marvus
#include "../marvus/marvus_sql.hpp"
#include "enum_entity.h"
#include "money_flow.h"

namespace marvus
{

enum class EnumItemTable
{
	ENTITY,
	CATEGORY
};

enum class GroupMonthBy
{
	ENTITY,
	CATEGORY
};

class Database
{
private:
	QSqlDatabase database;
	QString m_last_error;
	QSqlQueryModel* select(QObject* parent, const QString& select_sql);
public:
	Database();
	bool open_database(const QString& DB_NAME = "marvus.db");
	bool initialize_database();
	//
	int insert_category(const EnumEntity& category);
	int insert_entity(const EnumEntity& entity);
	int insert_money_flow(const MoneyFlow& money_flow);
	//
	QList<EnumItem> get_enum_items(QObject* parent, EnumItemTable table);
	QSqlQueryModel* get_month_expenses(QObject* parent, GroupMonthBy groupMonthBy, int month_number);
	//TODO: Turn into enum based selection
	QSqlQueryModel* get_current_month_expenses(QObject* parent);
	QSqlQueryModel* get_current_month_expenses_by_entity(QObject* parent);
	// END OF TODO
	QSqlQueryModel* get_entities(QObject* parent);
	QSqlQueryModel* get_categories(QObject* parent);
	QSqlQueryModel* get_money_flows(QObject* parent);
	QSqlQueryModel* get_year_overview(QObject* parent);
	//
	const QString& get_last_error() const;
	// IS functions
	bool is_open() const;
};

}

#endif // DATABASE_H
