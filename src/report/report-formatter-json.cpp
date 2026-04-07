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
#include <stdio.h>
#include <assert.h>
#include <stdarg.h>

#include "report-formatter-json.h"
#include "report-data-html.h"

report_formatter_json::report_formatter_json()
{
	first_section = true;
	in_section = false;
	add_exact("{\n  \"powertop_report\": [\n");
}

void report_formatter_json::finish_report()
{
	if (in_section) {
		add_exact("\n    }");
		in_section = false;
	}
	add_exact("\n  ]\n}\n");
}

string report_formatter_json::escape_string(const char *str)
{
	string res;
	assert(str);
	for (const char *i = str; *i; i++) {
		switch (*i) {
			case '\"': res += "\\\""; break;
			case '\\': res += "\\\\"; break;
			case '\b': res += "\\b"; break;
			case '\f': res += "\\f"; break;
			case '\n': res += "\\n"; break;
			case '\r': res += "\\r"; break;
			case '\t': res += "\\t"; break;
			default:
				if (*i < 32) {
					char buf[10];
					snprintf(buf, sizeof(buf), "\\u%04x", (unsigned int)*i);
					res += buf;
				} else {
					res += *i;
				}
		}
	}
	return res;
}

void report_formatter_json::add_header()
{
}

void report_formatter_json::end_header()
{
}

void report_formatter_json::add_logo()
{
}

void report_formatter_json::add_div(struct tag_attr * div_attr)
{
	if (in_section) {
		add_exact("\n    },");
	}
	if (!first_section && !in_section) {
		add_exact(",");
	}
	add_exact("\n    {\n");
	if (div_attr && div_attr->css_id) {
		addf_exact("      \"id\": \"%s\",\n", div_attr->css_id);
	}
	first_section = false;
	in_section = true;
}

void report_formatter_json::end_div()
{
}

void report_formatter_json::add_title(struct tag_attr *title_att, const char *title)
{
	addf_exact("      \"title\": \"%s\"", escape_string(title).c_str());
}

void report_formatter_json::add_navigation()
{
}

void report_formatter_json::add_summary_list(string *list, int size)
{
	int i;
	add_exact(",\n      \"summary\": {\n");
	for (i = 0; i < size; i += 2) {
		addf_exact("        \"%s\": \"%s\"", escape_string(list[i].c_str()).c_str(), escape_string(list[i+1].c_str()).c_str());
		if (i < size - 2)
			add_exact(",\n");
	}
	add_exact("\n      }");
}

void report_formatter_json::add_table(string *system_data, struct table_attributes* tb_attr)
{
	int i, j;
	add_exact(",\n      \"table\": [\n");
	for (i = 0; i < tb_attr->rows; i++) {
		add_exact("        [");
		for (j = 0; j < tb_attr->cols; j++) {
			addf_exact("\"%s\"", escape_string(system_data[i * tb_attr->cols + j].c_str()).c_str());
			if (j < tb_attr->cols - 1)
				add_exact(", ");
		}
		add_exact("]");
		if (i < tb_attr->rows - 1)
			add_exact(",\n");
	}
	add_exact("\n      ]");
}
