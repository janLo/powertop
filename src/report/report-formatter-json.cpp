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

#include <string>
#include <vector>

#include "report-formatter-json.h"
#include "report-data-html.h"



report_formatter_json::report_formatter_json()
{
}

void report_formatter_json::finish_report()
{
	stringstream ss;

	ss << "{\n  \"powertop_report\": [\n";
	int section_cnt = 0;
	for (auto &section : sections) {
		if (section_cnt++ > 0) {
			ss << ",\n";
		}
		ss << "  {\n";
		ss << "    \"title\": \"" << section.title << "\"";
		if (!section.summaries.empty()) {
			ss << ",\n    \"summaries\": [\n";
			int i = 0;
			for (auto &summary : section.summaries) {
				if (i > 0) {
					ss << ",\n";
				}
				ss << summary;
				i++;
			}
			ss << "\n    ]";
		}
		if (!section.tables.empty()) {
			ss << ",\n    \"tables\": [\n";
			int i = 0;
			for (auto &table : section.tables) {
				if (i > 0) {
					ss << ",\n";
				}
				ss << table;
				i++;
			}
			ss << "\n    ]";
		}
		ss << "\n  }";
	}
	ss << "]\n}\n";
	add_exact(ss.str().c_str());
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
			case '\v': res += "\\v"; break;
			default:
				if (*i < 32) {
					char buf[12];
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
	sections.emplace_back();
}

void report_formatter_json::end_div()
{
}

void report_formatter_json::add_title(struct tag_attr *title_att, const char *title)
{
	json_section &section = sections.back();

	section.title = escape_string(title);
}

void report_formatter_json::add_navigation()
{
}

void report_formatter_json::add_summary_list(string *list, int size)
{
	json_section &section = sections.back();
	stringstream ss;

	ss << "      {\n";
	for (int i = 0; i < size - 1; i += 2) {
		if (i > 0) {
			ss << ",\n";
		}
		ss << "        \"" << escape_string(list[i].c_str()) << "\": \"" << escape_string(list[i + 1].c_str()) << "\"";;
	}
	ss << "\n      }";

	section.summaries.emplace_back(ss.str());
}

void report_formatter_json::add_table(string *system_data, struct table_attributes* tb_attr)
{
	json_section &section = sections.back();
	stringstream ss;

	ss << "      [\n";
	for (int i = 0; i < tb_attr->rows; i++) {
		if (i > 0) {
			ss << ",\n";
		}
		ss << "        [";
		for (int j = 0; j < tb_attr->cols; j++) {
			if (j > 0) {
				ss << ", ";
			}

			string tmp_str = system_data[i * tb_attr->cols + j];
			if (tmp_str == "&nbsp;")
				tmp_str = "";

			ss << "\"" << escape_string(tmp_str.c_str()) << "\"";
		}
		ss << "]";
	}
	ss << "\n      ]";

	section.tables.emplace_back(ss.str());
}
