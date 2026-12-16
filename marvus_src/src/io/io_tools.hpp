//==============================================================================
// Author     : riyufuchi
// Created on : 2026-04-28
// Last edit  : 2026-12-16
// Copyright  : Copyright (c) 2026, riyufuchi
//==============================================================================
#ifndef IO_TOOLS_HPP
#define IO_TOOLS_HPP

//STL
#include <optional>
#include <fstream>
// Marvus
#include "../database/enum_entity.h"
#include "../database/money_flow.h"
// Qt
#include <QMessageBox>
#include <QFileDialog>
#include <QFile>
#include <QJsonDocument>
#include <QDir>
#include <QFile>
#include <QTextStream>

namespace marvus
{

using QJsonOptional = std::optional<QJsonDocument>;

inline QJsonOptional import_json(QWidget* parent)
{
	QString fileName = QFileDialog::getOpenFileName(
		parent,
		"Open JSON",
		"",
		"JSON Files (*.json)"
	);

	if (fileName.isEmpty())
		return std::nullopt;

	QFile file(fileName);
	if (!file.open(QIODevice::ReadOnly))
		return std::nullopt;

	QByteArray data = file.readAll();
	file.close();

	return QJsonDocument::fromJson(data);
}

inline bool export_csv(const QString& filename, const QList<EnumItem>& data)
{
	if (filename.isEmpty())
		return true;
	if (data.empty())
		return true;

	QFile file(filename);
	if (!file.open(QIODevice::WriteOnly | QIODevice::Text))
		return true;

	QTextStream csv_file(&file);

	for (const auto& item : data)
	{
		csv_file << item.id << ";" << item.name << "\n";
	}

	return false;
}

inline bool export_csv(const QString& filename, const QList<MoneyFlow>& data)
{
	if (filename.isEmpty())
		return true;
	if (data.empty())
		return true;

	QFile file(filename);
	if (!file.open(QIODevice::WriteOnly | QIODevice::Text))
		return true;

	QTextStream csv_file(&file);

	for (const auto& item : data)
	{
		csv_file << item.get_entity_id() << ";" << item.get_category_id() << ";" << item.get_value() << ";" << item.get_date() << "\n";
	}

	return false;
}

}

#endif // IO_TOOLS_HPP
