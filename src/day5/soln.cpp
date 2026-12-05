#include "day5.hpp"


// ============================================================
// Solution 1
// ============================================================
unique_ptr<Command> parse_string(string& s)
{
    unique_ptr<Command> cmd;

    if (AddCommand::checkCommand(s))
        cmd = make_unique<AddCommand>();
    else if (MultCommand::checkCommand(s))
        cmd = make_unique<MultCommand>();
    else if (DivCommand::checkCommand(s))
        cmd = make_unique<DivCommand>();
    else if (MapCommand::checkCommand(s))
        cmd = make_unique<MapCommand>();
    else if (OctCommand::checkCommand(s))
        cmd = make_unique<OctCommand>();
    else if (BackSpaceCommand::checkCommand(s))
        cmd = make_unique<BackSpaceCommand>();
    else
        throw invalid_argument("Invalid command: " + s);

    cmd->parse(s);
    return cmd;
}


void soln1() {
    // input handling
    vector<unique_ptr<Command>> commands;

    string s;
    while (cin >> s) 
    {
        cout << "Check Input: " << s << endl;
        commands.push_back(parse_string(s));
    }
    // BFS with limit depth to find all reachable 
    // number that can generate by executing the commands 
    int depth = 3;

    queue<pair<long long, int>> q;
    unordered_set<long long> visited;

    q.push({0, 0});
    visited.insert(0);

    while (!q.empty())
    {
        auto [x, d] = q.front();
        q.pop();

        if (d == depth)
            continue;

        for (auto& cmd : commands)
        {
            long long next = cmd->execute(x);

            if (visited.find(next) == visited.end())
            {
                visited.insert(next);
                q.push({next, d + 1});
            }
        }
    }

    long long sum = 0;
    for (auto x : visited)
    {
        cout << x << " ";
        sum += x;
    }


    cout << endl;
    cout << "Count: " << visited.size() << endl;
    cout << "Sum: " << sum << endl;
}

void soln2() {
    // same as 1, but the limit is on width of the number, if the number exceeds 4 digits
    // do not proceed
    // Input handling
    vector<unique_ptr<Command>> commands;

    string s;
    while (cin >> s)
    {
        cout << "Check Input: " << s << endl;
        commands.push_back(parse_string(s));
    }

    const long long limit = 9999;

    queue<long long> q;
    unordered_set<long long> visited;

    q.push(0);
    visited.insert(0);

    while (!q.empty())
    {
        long long x = q.front();
        q.pop();

        for (auto& cmd : commands)
        {
            long long next = cmd->execute(x);

            if (next > limit)
                continue;

            if (visited.find(next) == visited.end())
            {
                visited.insert(next);
                q.push(next);
            }
        }
    }

    long long sum = 0;
    for (auto x : visited)
    {
        cout << x << " ";
        sum += x;
    }

    cout << endl;
    cout << "Count: " << visited.size() << endl;
    cout << "Sum: " << sum << endl;
}

// ============================================================
// Main Entry
// ============================================================

int main() {
    // soln1();
    soln2();
}