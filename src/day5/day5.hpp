#include <bits/stdc++.h>
using namespace std;

// ============================================================
// Command interface
// ============================================================

class Command
{
public:
    virtual long long execute(long long x) = 0;
    virtual void parse(string &s) = 0;
};

// ============================================================
// Add Command Implementation
// ============================================================

class AddCommand : public Command
{
private:
    long long num;

public:
    long long execute(long long x) override;
    void parse(string &s) override;
    static bool checkCommand(string &s);
};

long long AddCommand::execute(long long x)
{
    if (x == 0)
        return this->num;
    else
        return 10LL * x + this->num;
}

bool AddCommand::checkCommand(string &s)
{
    static const regex pattern(R"(\[[0-9]+\])");
    return regex_match(s, pattern);
}

void AddCommand::parse(string &s)
{
    num = stoll(s.substr(1, s.size() - 2));
}

// ============================================================
// Multiplication Command Implementation
// ============================================================

class MultCommand : public Command
{
private:
    long long num;

public:
    long long execute(long long x) override;
    void parse(string &s) override;
    static bool checkCommand(string &s);
};

bool MultCommand::checkCommand(string &s)
{
    static const regex pattern(R"(\[\*[0-9]+\])");
    return regex_match(s, pattern);
}

void MultCommand::parse(string &s)
{
    num = stoll(s.substr(2, s.size() - 3));
}

long long MultCommand::execute(long long x)
{
    return this->num * x;
}

// ============================================================
// Division Command Implementation
// ============================================================

class DivCommand : public Command
{
private:
    long long num;

public:
    long long execute(long long x) override;
    void parse(string &s) override;
    static bool checkCommand(string &s);
};

bool DivCommand::checkCommand(string &s)
{
    static const regex pattern(R"(\[/[0-9]+\])");
    return regex_match(s, pattern);
}

void DivCommand::parse(string &s)
{
    num = stoll(s.substr(2, s.size() - 3));
}

long long DivCommand::execute(long long x)
{
    assert(this->num != 0);
    return x / this->num;
}

// ============================================================
// Map Command Implementation
// ============================================================

class MapCommand : public Command
{
private:
    long long from;
    long long to;

public:
    long long execute(long long x) override;
    void parse(string &s) override;
    static bool checkCommand(string &s);
};

bool MapCommand::checkCommand(string &s)
{
    static const regex pattern(R"(\[[0-9]+->[0-9]+\])");
    return regex_match(s, pattern);
}

void MapCommand::parse(string &s)
{
    size_t pos = s.find("->");

    from = stoll(s.substr(1, pos - 1));
    to = stoll(s.substr(pos + 2, s.size() - pos - 3));
}

long long MapCommand::execute(long long x) {
    vector<long long> store;
    // map into list;
    long long temp = x, r = 0LL;
    if (x == 0 && this->from == 0) {
        return this->to;
    }
    while (temp > 0) {
        r = temp % 10LL;
        temp = temp / 10LL;
        if (r == this->from) store.push_back(this->to);
        else store.push_back(r);
    }

    // recover from list in the reverse order
    reverse(store.begin(), store.end());
    long long out = 0;

    for (auto& p : store) {
        out *= 10;out += p;
    }
    return out;
}

// ============================================================
// Octal Conversion Implementation
// ============================================================

class OctCommand : public Command
{
public:
    long long execute(long long x) override;
    void parse(string &s) override;
    static bool checkCommand(string &s);
};

bool OctCommand::checkCommand(string &s)
{
    return s == "[oct]";
}

void OctCommand::parse(string &s)
{
    // No parameters to parse
}

long long OctCommand::execute(long long dec)
{
    if (dec == 0) return dec;
    string out = "";
    while (dec > 0LL)
    {
        long long mod = dec % 8LL;
        long long quot = dec / 8LL;
        out += to_string(mod);
        dec = quot;
    }

    reverse(out.begin(), out.end());
    // cout << "Check string conversion: " << out << endl;
    return stoll(out);
}

class BackSpaceCommand : public Command
{
public:
    long long execute(long long x) override;
    void parse(string &s) override;
    static bool checkCommand(string &s);
};

bool BackSpaceCommand::checkCommand(string &s)
{
    return s == "[bksp]";
}

void BackSpaceCommand::parse(string &s)
{
    // No parameters to parse
}

long long BackSpaceCommand::execute(long long x) {return x / 10;}