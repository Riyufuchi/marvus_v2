//==============================================================================
// Author     : riyufuchi
// Created on : 2026-04-15
// Last edit  : 2026-12-16
// Copyright  : Copyright (c) 2026, riyufuchi
//==============================================================================
#include "main_window.h"
#include "ui_main_window.h"

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent), ui(new Ui::MainWindow), current_tab_view(TabView::CURRENT_MONTH)
{
	ui->setupUi(this);
	on_actionOpen_triggered();
}

MainWindow::~MainWindow()
{
	delete ui;
}

void MainWindow::refresh_current_tab()
{
	model_map[current_tab_view]->refresh();
}

void MainWindow::on_actionExit_triggered()
{
	QApplication::quit();
}

void MainWindow::on_actionImport_triggered()
{
	//controller.import_from_json_to_db(this);

	for (const auto& c : marvus::categories())
	{
		if (!controller.expose_db().insert_category(c))
		{
			QMessageBox::critical(this, c.get_name(), controller.expose_db().get_last_error());
			break;
		}
	}

	for (const auto& e : marvus::entities())
	{
		if (!controller.expose_db().insert_entity(e))
		{
			QMessageBox::critical(this, e.get_name(), controller.expose_db().get_last_error());
			break;
		}
	}

	for (const auto& mf : marvus::money_flow_october())
	{
		if (!controller.expose_db().insert_money_flow(mf))
		{
			QMessageBox::critical(this, mf.get_date(), controller.expose_db().get_last_error());
			break;
		}
	}

	for (const auto& mf : marvus::money_flow_november())
	{
		if (!controller.expose_db().insert_money_flow(mf))
		{
			QMessageBox::critical(this, mf.get_date(), controller.expose_db().get_last_error());
			break;
		}
	}

	for (const auto& mf : marvus::money_flow_december())
	{
		if (!controller.expose_db().insert_money_flow(mf))
		{
			QMessageBox::critical(this, mf.get_date(), controller.expose_db().get_last_error());
			break;
		}
	}

	entity_model->refresh();
	category_model->refresh();

	for (const auto& model : model_map)
		model.second->refresh();
}

void  MainWindow::init_models()
{
	this->entity_model = controller.select_entities(this);
	ui->entity_view->setModel(entity_model);
	ui->entity_view->setEditTriggers(QAbstractItemView::NoEditTriggers);

	this->category_model = controller.select_categories(this);
	ui->category_view->setModel(category_model);
	ui->category_view->setEditTriggers(QAbstractItemView::NoEditTriggers);

	model_map[TabView::MONTH] = std::unique_ptr<QSqlQueryModel>(controller.select_month(this, marvus::GroupMonthBy::CATEGORY, 10));
	model_map[TabView::CURRENT_MONTH] = std::unique_ptr<QSqlQueryModel>(controller.select(this, marvus::GroupMonthBy::CATEGORY));
	model_map[TabView::ALL_LOGS] = std::unique_ptr<QSqlQueryModel>(controller.select_money_flows(this));
	model_map[TabView::YEAR_OVERVIEW] = std::unique_ptr<QSqlQueryModel>(controller.select_year(this, marvus::SummaryYearBy::OVERVIEW));
	model_map[TabView::CURRENT_MONTH_BY_ENTITY] = std::unique_ptr<QSqlQueryModel>(controller.select(this, marvus::GroupMonthBy::ENTITY));
	model_map[TabView::YEAR_SUMMARY] = std::unique_ptr<QSqlQueryModel>(controller.select_year(this, marvus::SummaryYearBy::SUMMARY));
	model_map[TabView::YEAR_SUMMARY_BY_ENTITY] = std::unique_ptr<QSqlQueryModel>(controller.select_year(this, marvus::SummaryYearBy::SUMMARY_BY_ENTITY));

	ui->db_view->setModel(model_map.at(TabView::CURRENT_MONTH).get());
	ui->db_view->setEditTriggers(QAbstractItemView::NoEditTriggers);
}

void MainWindow::on_actionNew_triggered()
{
	controller.create_new_database(this);
	init_models();
}

void MainWindow::on_actionOpen_triggered()
{
	if (!controller.open_database(this))
	{
		init_models();
	}
}

void MainWindow::select_model(TabView tabView)
{
	current_tab_view = tabView;
	ui->db_view->setModel(model_map.at(tabView).get());
}

void MainWindow::on_actionAll_logs_triggered()
{
	select_model(TabView::ALL_LOGS);
}


void MainWindow::on_actionYear_overview_triggered()
{
	select_model(TabView::YEAR_OVERVIEW);
}


void MainWindow::on_actionBy_category_triggered()
{
	select_model(TabView::CURRENT_MONTH);
}


void MainWindow::on_actionBy_Entity_triggered()
{
	select_model(TabView::CURRENT_MONTH_BY_ENTITY);
}


void MainWindow::on_actionAdd_triggered()
{
	if (controller.open_database(this))
		return;
	MoneyFlowDialog dialog(this);
	dialog.fill_entity_combobox(controller.select_enum_item(this, marvus::EnumItemTable::ENTITY));
	dialog.fill_category_combobox(controller.select_enum_item(this, marvus::EnumItemTable::CATEGORY));
	dialog.fill_date_edit();
	dialog.fill_value_edit();
	if (dialog.exec() == QDialog::Rejected)
		return;
	marvus::MoneyFlow data;
	dialog.obtain_result(data);
	controller.insert_money_flow(this, data);
	refresh_current_tab();
}


void MainWindow::on_actionBy_Category_triggered()
{
	select_model(TabView::MONTH);
}


void MainWindow::on_actionRefresh_triggered()
{
	refresh_current_tab();
}

void MainWindow::on_actionBy_Entity_2_triggered()
{
	select_model(TabView::YEAR_SUMMARY_BY_ENTITY);
}

void MainWindow::on_actionBy_Category_2_triggered()
{
	select_model(TabView::YEAR_SUMMARY);
}


void MainWindow::on_actionExport_triggered()
{
	QString folder = "output_data/backup";
	QDir dir;
	if (!dir.mkpath(folder))
	{
		QMessageBox::critical(this, tr("Chyba IO"), tr("Nepodařilo se vytvořit složky."));
		return;
	}
	if (marvus::export_csv(QDir(folder).filePath("entities.csv") , controller.select_enum_item(this, marvus::EnumItemTable::ENTITY)))
	{
		QMessageBox::critical(this, tr("Chyba IO"), tr("Nepodařilo se vytvořit entities.csv."));
		return;
	}
	marvus::export_csv(QDir(folder).filePath("categories.csv"), controller.select_enum_item(this, marvus::EnumItemTable::CATEGORY));
	marvus::export_csv(QDir(folder).filePath("money_flows.csv"), controller.select_mf(this));
}

