/* Copyright (c) 2012 Samsung Electronics Co., Ltd.
 *	http://www.samsung.com/
 *
 * This file is part of PowerTOP
 *
 * This program file is free software; you can redistribute it and/or modify it
 * under the terms of the GNU General Public License as published by the
 * Free Software Foundation; version 2 of the License.
 *
 * This program is distributed in the hope that it will be useful, but WITHOUT
 * ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
 * FITNESS FOR A PARTICULAR PURPOSE.  See the GNU General Public License
 * for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program in a file named COPYING; if not, write to the
 * Free Software Foundation, Inc,
 * 51 Franklin Street, Fifth Floor,
 * Boston, MA 02110-1301 USA
 * or just google for it.
 *
 * JSON report generator.
 * 2026.04 */
#ifndef _REPORT_FORMATTER_JSON_H_
#define _REPORT_FORMATTER_JSON_H_

#include <string>
#include <vector>
#include "report-formatter-base.h"

using namespace std;

struct json_section {
	string id;
	string title;
	vector<string> tables;
	vector<string> summaries;
};

class report_formatter_json: public report_formatter_string_base
{
public:
	report_formatter_json();
	void finish_report();

	/* Report Style */
	void add_logo();
	void add_header();
	void end_header();
	void add_div(struct tag_attr *div_attr);
	void end_div();
	void add_title(struct tag_attr *title_att, const char *title);
	void add_navigation();
	void add_summary_list(string *list, int size);
	void add_table(string *system_data, struct table_attributes *tb_attr);

private:
	string escape_string(const char *str);
	vector<json_section> sections;
};

#endif /* _REPORT_FORMATTER_JSON_H_ */
