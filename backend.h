#include <fstream>
#include <string>
#include <set>
#include <map>
#include <vector>
#include <algorithm>

class TuringMachine {
public:
	int tape_begin = 0;
	int cnt_cond = 1;
	bool run = false;
	std::pair<int, int> error;
	std::pair<int, int> cur;
	int cur_on_tape = 0;
	char go = 'P';

	TuringMachine() {};
	bool set_tape(std::string);
	std::string get_tape();
	void change_alphabets(std::string, std::string);
	std::vector<char> get_headers();
	void add_condition();
	void delete_condition();
	void make_step();
	void save(std::vector<std::vector<std::string>>);
	bool check();
	std::map<char, std::vector<std::string>> get_cond();
	std::vector<char> return_tape();
	void break_to_begin();
	int get_curcond();

private:
	int coord = 0;
	int cur_cond = 0;
	std::set<char> tape_alphabet_, additional_alphabet_;
	std::string tape;
	std::map<char, std::vector<std::string>> conditions;
};

bool TuringMachine::set_tape(std::string word) {
	if (word == "") {
		word += ' ';
	}
	for (auto el : word) {
		if (tape_alphabet_.find(el) == tape_alphabet_.end() && el != ' ') {
			return false;
		}
	}
	tape = word;
	std::ofstream out("tape.txt");
	out << word;
	return true;
}

std::string TuringMachine::get_tape() {
	std::ifstream in("tape.txt");
	std::string ans;
	std::getline(in, ans);
	return ans;
}

void TuringMachine::change_alphabets(std::string s, std::string t) {
	std::set<char> a, b;
	for (auto el : s) {
		if (el != 'L' && el != 'R' && el != ' ' && el != ';' && el != '!') {
			a.insert(el);
		}
	}
	for (auto el : t) {
		if (el != 'L' && el != 'R' && el != ' ' && el != ';' && el != '!' && a.find(el) == a.end()) {
			b.insert(el);
		}
	}
	bool ok = true;
	for (auto el : tape_alphabet_) {
		if (a.find(el) == a.end()) {
			ok = false;
			break;
		}
	}
	for (auto el : additional_alphabet_) {
		if (b.find(el) == b.end()) {
			ok = false;
			break;
		}
	}
	if (ok) {
		conditions[' '].resize(cnt_cond);
		for (auto el : a) {
			if (tape_alphabet_.find(el) == tape_alphabet_.end()) {
				conditions[el] = std::vector<std::string>(cnt_cond);
				tape_alphabet_.insert(el);
			}
		}
		for (auto el : b) {
			if (additional_alphabet_.find(el) == additional_alphabet_.end()) {
				conditions[el] = std::vector<std::string>(cnt_cond);
				additional_alphabet_.insert(el);
			}
		}
	}
	else {
		for (auto el : tape_alphabet_) {
			conditions.erase(el);
		}
		for (auto el : additional_alphabet_) {
			conditions.erase(el);
		}
		cnt_cond = 1;
		tape_alphabet_ = a;
		additional_alphabet_ = b;
		for (auto el : tape_alphabet_) {
			conditions[el] = std::vector<std::string>(1);
		}
		for (auto el : additional_alphabet_) {
			conditions[el] = std::vector<std::string>(1);
		}
		conditions[' '] = std::vector<std::string>(1);
	}
}

std::vector<char> TuringMachine::get_headers() {
	std::vector<char> ans;
	for (auto el : tape_alphabet_) {
		ans.push_back(el);
	}
	ans.push_back(' ');
	for (auto el : additional_alphabet_) {
		ans.push_back(el);
	}
	return ans;
}

void TuringMachine::add_condition() {
	cnt_cond++;
	std::vector<char> hdrs = get_headers();
	for (auto el : hdrs) {
		conditions[el].push_back("");
	}
}

void TuringMachine::delete_condition() {
	if (cnt_cond == 1) {
		return;
	}
	cnt_cond--;
	std::vector<char> hdrs = get_headers();
	for (auto el : hdrs) {
		conditions[el].pop_back();
	}
}

void TuringMachine::save(std::vector<std::vector<std::string>> table) {
	std::vector<char> hdrs = get_headers();
	for (int i = 0; i < cnt_cond; ++i) {
		for (int j = 0; j < hdrs.size(); ++j) {
			conditions[hdrs[j]][i] = table[i][j];
		}
	}
	return;
}

bool TuringMachine::check() {
	std::vector<char> hdrs = get_headers();
	error = std::make_pair(-2, -2);
	for (int i = 0; i < cnt_cond; ++i) {
		for (int j = 0; j < hdrs.size(); ++j) {
			std::string s = conditions[hdrs[j]][i];
			if (s != "") {
				std::string a, b, c;
				int cnt = 0;
				for (auto el : s) {
					if (el != ';') {
						if (cnt == 0) {
							a += el;
						}
						else if (cnt == 1) {
							b += el;
						}
						else if (cnt == 2) {
							c += el;
						}
					}
					else {
						cnt++;
						if (cnt == 3) {
							error = std::make_pair(i, j);
							return false;
						}
					}
				}
				if (cnt == 0) {
					if (a.size() == 1) {
						if (a[0] != 'L' && a[0] != 'R') {
							if (a[0] == '!') {
								error = std::make_pair(-1, -1);
							}
							else if (tape_alphabet_.find(a[0]) == tape_alphabet_.end() && additional_alphabet_.find(a[0]) == additional_alphabet_.end()) {
								error = std::make_pair(i, j);
								return false;
							}
						}
					}
					else {
						if (a.size() > 0 && a[0] == 'q' && a.size() < 10) {
							std::string num = "";
							for (int u = 1; u < a.size(); ++u) {
								if (isdigit(a[u])) {
									num += a[u];
								}
								else {
									error = std::make_pair(i, j);
									return false;
								}
							}
							if (std::stoi(num) >= cnt_cond) {
								error = std::make_pair(i, j);
								return false;
							}
						}
						else {
							error = std::make_pair(i, j);
							return false;
						}
					}
				}
				else if (cnt == 2) {
					if (a.size() == 1) {
						if (tape_alphabet_.find(a[0]) == tape_alphabet_.end() && additional_alphabet_.find(a[0]) == additional_alphabet_.end()) {
							error = std::make_pair(i, j);
							return false;
						}
					}
					else {
						error = std::make_pair(i, j);
						return false;
					}
					if (b.size() == 1) {
						if (b[0] != 'R' && b[0] != 'L') {
							error = std::make_pair(i, j);
							return false;
						}
					}
					else {
						error = std::make_pair(i, j);
						return false;
					}
					if (c.size() > 0 && c[0] == 'q' && c.size() < 10) {
						std::string num = "";
						for (int u = 1; u < c.size(); ++u) {
							if (isdigit(c[u])) {
								num += c[u];
							}
							else {
								error = std::make_pair(i, j);
								return false;
							}
						}
						if (std::stoi(num) >= cnt_cond) {
							error = std::make_pair(i, j);
							return false;
						}
					}
					else {
						if (c.size() == 1 && c[0] == '!') {
							error = std::make_pair(-1, -1);
						}
						else {
							error = std::make_pair(i, j);
							return false;
						}
					}
				}
				else if (cnt == 1) {
					if (a.size() == 1) {
						if (a[0] != 'L' && a[0] != 'R') {
							if (tape_alphabet_.find(a[0]) == tape_alphabet_.end() && additional_alphabet_.find(a[0]) == additional_alphabet_.end()) {
								error = std::make_pair(i, j);
								return false;
							}
						}
					}
					else {
						error = std::make_pair(i, j);
						return false;
					}
					if (b.size() == 1 && a[0] != 'L' && a[0] != 'R') {
						if (b[0] == '!') {
							error = std::make_pair(-1, -1);
						}
						else if (b[0] != 'L' && b[0] != 'R') {
							error = std::make_pair(i, j);
							return false;
						}
					}
					else {
						if (b.size() > 0 && b[0] == 'q' && b.size() < 10) {
							std::string num = "";
							for (int u = 1; u < b.size(); ++u) {
								if (isdigit(b[u])) {
									num += b[u];
								}
								else {
									error = std::make_pair(i, j);
									return false;
								}
							}
							if (std::stoi(num) >= cnt_cond) {
								error = std::make_pair(i, j);
								return false;
							}
						}
						else {
							if (b[0] == '!') {
								error = std::make_pair(-1, -1);
							}
							else {
								error = std::make_pair(i, j);
								return false;
							}
						}
					}
				}
			}
		}
	}
	return error.first == -1;
}

std::vector<char> TuringMachine::return_tape() {
	std::vector<char> arr;
	for (int i = tape_begin; i < tape_begin + 15; ++i) {
		if (i == coord) {
			cur_on_tape = i - tape_begin;
		}
		if (i < 0 || i >= tape.size()) {
			arr.push_back(' ');
		}
		else {
			arr.push_back(tape[i]);
		}
	}
	return arr;
}

void TuringMachine::make_step() {
	std::vector<char> hdrs = get_headers();
	int x = find(hdrs.begin(), hdrs.end(), tape[coord]) - hdrs.begin();
	cur = std::make_pair(cur_cond, x);
	std::string s = conditions[tape[coord]][cur_cond];
	if (s != "") {
		std::string a, b, c;
		int cnt = 0;
		for (auto el : s) {
			if (el != ';') {
				if (cnt == 0) {
					a += el;
				}
				else if (cnt == 1) {
					b += el;
				}
				else if (cnt == 2) {
					c += el;
				}
			}
			else {
				cnt++;
			}
		}
		if (cnt == 0) {
			if (a.size() == 1) {
				if (a[0] == 'L') {
					coord--;
					go = 'L';
					if (coord < 0) {
						coord = 4;
						tape = "     " + tape;
						tape_begin = 0;
						go = 'P';
					}
					if (coord < tape_begin) {
						tape_begin -= 5;
						go = 'P';
					}
				}
				else if (a[0] == 'R') {
					coord++;
					go = 'R';
					if (coord >= tape.size()) {
						tape += ' ';
					}
					if (coord >= tape_begin + 15) {
						tape_begin += 5;
						go = 'P';
					}
				}
				else {
					if (a[0] == '!') {
						run = false;
						return;
					}
					tape[coord] = a[0];
				}
			}
			else {
				cur_cond = std::stoi(a.substr(1, a.size() - 1));
			}
		}
		else if (cnt == 1) {
			if (a[0] == 'L') {
				coord--;
				go = 'L';
				if (coord < 0) {
					coord = 4;
					tape = "     " + tape;
					tape_begin = 0;
					go = 'P';
				}
				if (coord < tape_begin) {
					tape_begin -= 5;
					go = 'P';
				}
			}
			else if (a[0] == 'R') {
				coord++;
				go = 'R';
				if (coord >= tape.size()) {
					tape += ' ';
				}
				if (coord >= tape_begin + 15) {
					tape_begin += 5;
					go = 'P';
				}
			}
			else {
				tape[coord] = a[0];
			}
			if (b.size() == 1) {
				if (b[0] == 'L') {
					coord--;
					go = 'L';
					if (coord < 0) {
						coord = 4;
						tape = "     " + tape;
						tape_begin = 0;
						go = 'P';
					}
					if (coord < tape_begin) {
						tape_begin -= 5;
						go = 'P';
					}
				}
				else if (b[0] == 'R') {
					coord++;
					go = 'R';
					if (coord >= tape.size()) {
						tape += ' ';
					}
					if (coord >= tape_begin + 15) {
						tape_begin += 5;
						go = 'P';
					}
				}
				else if (b[0] == '!') {
					run = false;
					return;
				}
			}
			else {
				cur_cond = std::stoi(b.substr(1, b.size() - 1));
			}
		}
		else if (cnt == 2) {
			tape[coord] = a[0];
			if (b[0] == 'L') {
				coord--;
				go = 'L';
				if (coord < 0) {
					coord = 4;
					tape = "     " + tape;
					tape_begin = 0;
					go = 'P';
				}
				if (coord < tape_begin) {
					tape_begin -= 5;
					go = 'P';
				}
			}
			else if (b[0] == 'R') {
				coord++;
				go = 'R';
				if (coord >= tape.size()) {
					tape += ' ';
				}
				if (coord >= tape_begin + 15) {
					tape_begin += 5;
					go = 'P';
				}
			}
			if (c.size() == '1' && c[0] == '!') {
				run = false;
				return;
			}
			else {
				cur_cond = std::stoi(c.substr(1, c.size() - 1));
			}
		}
	}
}

void TuringMachine::break_to_begin() {
	cur_cond = 0;
	coord = 0;
	cur_on_tape = 0;
	tape_begin = 0;
	std::ifstream in("tape.txt");
	tape = get_tape();
	go = 'P';
}
int TuringMachine::get_curcond() {
	return cur_cond;
}

std::map<char, std::vector<std::string>> TuringMachine::get_cond() {
	return conditions;
}