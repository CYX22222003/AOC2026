#pragma once

#include <memory>
#include <optional>
#include <sstream>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <utility>

namespace Day7
{
    using Cord = std::pair<long long, long long>;

    class Cordinate;
    using LookupTable = std::unordered_map<std::string, std::unique_ptr<Cordinate>>;

    // ============================================================
    // Coordinate definitions
    // ============================================================

    class Cordinate
    {
        mutable std::optional<Cord> cached;
        mutable bool evaluating = false;

        virtual Cord evaluate(const LookupTable &table) const = 0;

    public:
        virtual ~Cordinate() = default;

        Cord get_cord(const LookupTable &table) const
        {
            if (cached)
                return *cached;
            if (evaluating)
                throw std::logic_error("Cyclic coordinate reference");

            evaluating = true;
            try
            {
                cached = evaluate(table);
            }
            catch (...)
            {
                evaluating = false;
                throw;
            }
            evaluating = false;
            return *cached;
        }
    };

    class AbsoluteCordinate : public Cordinate
    {
        Cord position;

    public:
        AbsoluteCordinate(long long x, long long y) : position{x, y} {}

    private:
        Cord evaluate(const LookupTable &) const override
        {
            return position;
        }
    };

    class RelativeCordinate : public Cordinate
    {
        long long xd, yd;
        std::string base;

    public:
        RelativeCordinate(long long dx, long long dy, std::string key)
            : xd{dx}, yd{dy}, base{std::move(key)} {}

    private:
        Cord evaluate(const LookupTable &table) const override
        {
            auto [x, y] = table.at(base)->get_cord(table);
            return {x + xd, y + yd};
        }
    };

    class MedianCordinate : public Cordinate
    {
        std::string start, end;

        static long long midpoint(long long a, long long b)
        {
            // Compute (a + b) / 2 without overflowing or rounding.
            long long remainder = a % 2 + b % 2;
            return a / 2 + b / 2 + remainder / 2;
        }

    public:
        MedianCordinate(std::string first, std::string second)
            : start{std::move(first)}, end{std::move(second)} {}

    private:
        Cord evaluate(const LookupTable &table) const override
        {
            auto [x1, y1] = table.at(start)->get_cord(table);
            auto [x2, y2] = table.at(end)->get_cord(table);
            return {midpoint(x1, x2), midpoint(y1, y2)};
        }
    };

    // ============================================================
    // Parser and lazy lookup
    // ============================================================

    class Parser
    {
        LookupTable definitions;

        static Cord read_pair(const std::string &token)
        {
            std::istringstream in(token);
            long long x, y;
            char comma;
            if (!(in >> x >> comma >> y) || comma != ',' || !in.eof())
                throw std::invalid_argument("Invalid coordinate pair: " + token);
            return {x, y};
        }

    public:
        // Parse one definition. Referenced names may be defined later.
        void parse(const std::string &line)
        {
            std::istringstream in(line);
            std::string name, is, type, a, word, b, extra;
            if (!(in >> name >> is >> type) || is != "is")
                throw std::invalid_argument("Invalid definition: " + line);

            std::unique_ptr<Cordinate> definition;
            if (type == "at")
            {
                if (!(in >> a))
                    throw std::invalid_argument("Missing position: " + line);
                auto [x, y] = read_pair(a);
                definition = std::make_unique<AbsoluteCordinate>(x, y);
            }
            else if (type == "between")
            {
                if (!(in >> a >> word >> b) || word != "and")
                    throw std::invalid_argument("Expected 'between A and B': " + line);
                definition = std::make_unique<MedianCordinate>(a, b);
            }
            else
            {
                auto [dx, dy] = read_pair(type);
                if (!(in >> word >> a) || word != "from")
                    throw std::invalid_argument("Expected 'from A': " + line);
                definition = std::make_unique<RelativeCordinate>(dx, dy, a);
            }

            if (in >> extra)
                throw std::invalid_argument("Unexpected trailing input: " + line);
            definitions.try_emplace(name, std::move(definition));
        }

        Cord get_cord(const std::string &name) const
        {
            return definitions.at(name)->get_cord(definitions);
        }
    };
}