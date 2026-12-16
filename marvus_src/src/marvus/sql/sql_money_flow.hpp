//==============================================================================
// Author     : riyufuchi
// Created on : 2026-12-14
// Last edit  : 2026-12-14
// Copyright  : Copyright (c) 2026, riyufuchi
//==============================================================================
#ifndef SQL_MONEY_FLOW_HPP
#define SQL_MONEY_FLOW_HPP

namespace marvus_sql
{

constexpr auto create_money_flow_table = R"(
CREATE TABLE IF NOT EXISTS MONEY_FLOWS
(
flow_id INTEGER PRIMARY KEY,
entity_id INTEGER NOT NULL,
category_id INTEGER NOT NULL,
amount INTEGER NOT NULL,
date date NOT NULL,

FOREIGN KEY (entity_id) REFERENCES ENTITIES(entity_id),
FOREIGN KEY (category_id) REFERENCES CATEGORIES(category_id)
)
)";

constexpr auto insert_money_flow = R"(
INSERT INTO MONEY_FLOWS  (entity_id, category_id, amount, date)
VALUES (:entity_id, :category_id, :amount, :date)
)";


constexpr auto select_money_flows = R"(
SELECT * FROM MONEY_FLOWS;
)";

constexpr auto select_money_flows_by_month = R"(
SELECT
ENTITIES.entity_name AS "Entity",
CATEGORIES.category_name AS "Kategorie",
printf('%,.2f', MONEY_FLOWS.amount / 100.0) AS "Částka",
MONEY_FLOWS.date AS "Datum"
FROM MONEY_FLOWS
JOIN CATEGORIES
	ON MONEY_FLOWS.category_id = CATEGORIES.category_id
JOIN ENTITIES
	ON MONEY_FLOWS.entity_id = ENTITIES.entity_id
WHERE MONEY_FLOWS.date >= date(:date)
AND MONEY_FLOWS.date < date(:date, '+1 month')
)";

}

#endif // SQL_MONEY_FLOW_HPP
