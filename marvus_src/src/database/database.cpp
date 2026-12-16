//==============================================================================
// Author     : riyufuchi
// Created on : 2026-04-28
// Last edit  : 2026-12-16
// Copyright  : Copyright (c) 2026, riyufuchi
//==============================================================================
#include "database.h"


marvus::Database::Database() : database(QSqlDatabase::addDatabase("QSQLITE")), m_last_error("Unknown error")
{
}

bool marvus::Database::open_database(const QString& DB_NAME)
{
	database.setDatabaseName(DB_NAME);
	return database.open();
}

bool marvus::Database::initialize_database()
{
	QSqlQuery query(database);
	std::vector<QString> queries;
	queries.emplace_back("PRAGMA foreign_keys = ON");
	queries.emplace_back(marvus_sql::create_categories_table);
	queries.emplace_back(marvus_sql::create_entities_table);
	queries.emplace_back(marvus_sql::create_money_flow_table);

	for (const auto q : queries)
	{
		if (!query.exec(q))
		{
			m_last_error = query.lastError().text();
			return true;
		}
	}

	return false;
}

int marvus::Database::insert_category(const EnumEntity& category)
{
	QSqlQuery query(database);

	query.prepare(marvus_sql::insert_category);

	query.bindValue(":category_name", category.get_name());

	if (!query.exec())
	{
		m_last_error = query.lastError().text();
		return 0;
	}

	return query.lastInsertId().toInt();
}

int marvus::Database::insert_entity(const EnumEntity& entity)
{
	QSqlQuery query(database);

	query.prepare(marvus_sql::insert_entity);

	query.bindValue(":entity_name", entity.get_name());

	if (!query.exec())
	{
		m_last_error = query.lastError().text();
		return 0;
	}

	return query.lastInsertId().toInt();
}

int marvus::Database::insert_money_flow(const MoneyFlow& money_flow)
{
	QSqlQuery query(database);

	query.prepare(marvus_sql::insert_money_flow);

	query.bindValue(":entity_id", money_flow.get_entity_id());
	query.bindValue(":category_id", money_flow.get_category_id());
	query.bindValue(":amount", money_flow.get_value()); // -399 Kč
	query.bindValue(":date", money_flow.get_date());

	if (!query.exec())
	{
		m_last_error = query.lastError().text();
		return 0;
	}

	return query.lastInsertId().toInt();
}

const QString& marvus::Database::get_last_error() const
{
	return m_last_error;
}

QSqlQueryModel* marvus::Database::run_select_sql(QObject* parent, const QString& select_sql)
{
	QSqlQueryModel* model = new QSqlQueryModel(parent);

	model->setQuery(select_sql, database);

	if (model->lastError().isValid())
	{
		m_last_error = model->lastError().text();
		return 0;
	}

	return model;
}

QList<marvus::EnumItem> marvus::Database::get_enum_items(QObject* parent, EnumItemTable table)
{
	QList<EnumItem> items;
	QSqlQuery query;

	switch(table)
	{
	case marvus::EnumItemTable::ENTITY: query.prepare(marvus_sql::select_all_entities_ordered); break;
	case marvus::EnumItemTable::CATEGORY: query.prepare(marvus_sql::select_all_categories_ordered); break;
	}

	if (!query.exec())
	{
		m_last_error = query.lastError().text();
		return items;
	}

	while (query.next())
	{
		items.append({
			query.value(0).toInt(),
			query.value(1).toString()
		});
	}

	return items;
}

QList<marvus::MoneyFlow> marvus::Database::get_money_flows(QObject* parent)
{
	QList<MoneyFlow> items;
	QSqlQuery query;

	query.prepare(marvus_sql::select_money_flows);

	if (!query.exec())
	{
		m_last_error = query.lastError().text();
		return items;
	}

	MoneyFlow mf;

	while (query.next())
	{
		mf.set_id(query.value(0).toInt());
		mf.set_entity_id(query.value(1).toInt());
		mf.set_category_id(query.value(2).toInt());
		mf.set_value(query.value(3).toInt());
		mf.set_date(query.value(4).toString());
		items.append(mf);
	}

	return items;
}

QSqlQueryModel* marvus::Database::get_month_expenses(QObject* parent, GroupMonthBy groupMonthBy, int month_number)
{
	switch(groupMonthBy)
	{
	case marvus::GroupMonthBy::CATEGORY: return run_select_sql(parent, marvus_sql::select_current_month_expenses_10); break;
	case marvus::GroupMonthBy::ENTITY: return run_select_sql(parent, marvus_sql::select_current_month_expenses_by_entity_10); break;
	}
}

QSqlQueryModel* marvus::Database::get_current_month_expenses(QObject* parent, GroupMonthBy groupMonthBy)
{
	switch(groupMonthBy)
	{
	case marvus::GroupMonthBy::CATEGORY: return run_select_sql(parent, marvus_sql::select_current_month_expenses); break;
	case marvus::GroupMonthBy::ENTITY: return run_select_sql(parent, marvus_sql::select_current_month_expenses_by_entity); break;
	}
}

QSqlQueryModel* marvus::Database::get_entities(QObject* parent)
{
	return run_select_sql(parent, marvus_sql::select_all_entities);
}

QSqlQueryModel* marvus::Database::get_categories(QObject* parent)
{
	return run_select_sql(parent, marvus_sql::select_all_categories);
}

QSqlQueryModel* marvus::Database::get_money_flows_by_month(QObject* parent, const QDate& date)
{
	if (!date.isValid())
	{
		return nullptr;
	}

	QSqlQuery query(database);

	query.prepare(marvus_sql::select_money_flows_by_month);

	query.bindValue(":date", date.toString(Qt::ISODate));

	if (!query.exec())
	{
		m_last_error = query.lastError().text();
		return 0;
	}

	QSqlQueryModel* model = new QSqlQueryModel(parent);

	model->setQuery(std::move(query));

	if (model->lastError().isValid())
	{
		m_last_error = model->lastError().text();
		delete model;
		return 0;
	}

	return model;
}

QSqlQueryModel* marvus::Database::get_year(QObject* parent, SummaryYearBy summary_year_by)
{
	switch (summary_year_by)
	{
	case marvus::SummaryYearBy::SUMMARY: return  run_select_sql(parent, marvus_sql::year_summary);
	case marvus::SummaryYearBy::OVERVIEW: return run_select_sql(parent, marvus_sql::year_overview);
	case marvus::SummaryYearBy::SUMMARY_BY_ENTITY: return run_select_sql(parent, marvus_sql::year_summary_by_entity);
	}
}

bool marvus::Database::is_open() const
{
	return database.isOpen();
}
