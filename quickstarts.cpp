// simdjson.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include "..\..\..\..\Downloads\simdjson.h"
using namespace simdjson;
using namespace std;
#include <unordered_map>

void print_Type(const char* type)
{
    std::cout << "(" << type << ")\n";
}

void infer_schema(ondemand::value element, int indent = 2)
{
    if (element.type() == ondemand::json_type::array)
    {
        ondemand::array arr = element.get_array();
        for (ondemand::array_iterator it = arr.begin(); it != arr.end(); ++it)
        {
            infer_schema((*it).value(), indent);
            break;
        }
        return;
    }

    if (element.type() == ondemand::json_type::object)
    {
        ondemand::object obj = element.get_object();
        for (ondemand::object_iterator it = obj.begin(); it != obj.end(); ++it)
        {
            ondemand::field field = *it;
            ondemand::raw_json_string key = field.key();
            ondemand::value val = field.value();

            for (int i = 0; i < indent; i++) std::cout << ' ';
            std::cout << "- " << key << ": ";

            ondemand::json_type type = val.type();

            if (type == ondemand::json_type::string)
            {
                print_Type("String");
            }

            else if (type == ondemand::json_type::number)
            {
                bool is_int = val.is_integer();
                if (is_int)
                    print_Type("Integer");
                else
                    print_Type("Float");
            }

            else if (type == ondemand::json_type::boolean)
            {
                print_Type("Boolean");
            }

            else if (type == ondemand::json_type::null)
            {
                print_Type("Null");
            }

            else if (type == ondemand::json_type::array)
            {
                ondemand::array arr = val.get_array();
                ondemand::array_iterator ait = arr.begin();
                std::cout << "(Array of ";
                if (ait != arr.end())
                {
                    ondemand::value first_val = (*ait).value();
                    ondemand::json_type first_type = first_val.type();

                    if (first_type == ondemand::json_type::string)
                        std::cout << "Strings)\n";

                    else if (first_type == ondemand::json_type::number)
                    {
                        if (first_val.is_integer())
                            std::cout << "Integers)\n";
                        else
                            std::cout << "Floats)\n";
                    }

                    else if (first_type == ondemand::json_type::boolean)
                        std::cout << "Booleans)\n";

                    else if (first_type == ondemand::json_type::object)
                    {
                        std::cout << "Objects)\n";
                        infer_schema(first_val, indent + 2);
                    }

                    else
                        print_Type("Unknown)");
                }

                else
                {
                    print_Type("Unknown");
                }
            }

            else if (type == ondemand::json_type::object)
            {
                print_Type("Object");
                infer_schema(val, indent + 2);
            }

            else
            {
                print_Type("Unknown");
            }
        }
    }
}

void basics_treewalk() 
{
    padded_string json = R"( [
  { "make": "Toyota", "model": "Camry",  "year": 2018, "tire_pressure": [ 40.1, 39.9, 37.7, 40.4 ] },
  { "make": "Kia",    "model": "Soul",   "year": 2012, "tire_pressure": [ 30.1, 31.0, 28.6, 28.7 ] },
  { "make": "Toyota", "model": "Tercel", "year": 1999, "tire_pressure": [ 29.8, 30.0, 30.2, 30.5 ] }
] )"_padded;
    ondemand::parser parser;
    ondemand::document doc = parser.iterate(json);
    ondemand::value val = doc;
    std::cout << "Schema:" << std::endl;
    infer_schema(val, 2);
}



void recursive_print_json(ondemand::value element) {
    bool add_comma;
    switch (element.type()) {
    case ondemand::json_type::array:
        cout << "[";
        add_comma = false;
        for (auto child : element.get_array()) {
            if (add_comma) {
                cout << ",";
            }
            // We need the call to value() to get
            // an ondemand::value type.
            recursive_print_json(child.value());
            add_comma = true;
        }
        cout << "]";
        break;
    case ondemand::json_type::object:
        cout << "{";
        add_comma = false;
        for (auto field : element.get_object()) {
            if (add_comma) {
                cout << ",";
            }
            // key() returns the key as it appears in the raw
            // JSON document, if we want the unescaped key,
            // we should do field.unescaped_key().
            // We could also use field.escaped_key() if we want
            // a std::string_view instance, but we do not need
            // escaping.
            cout << "\"" << field.key() << "\": ";
            recursive_print_json(field.value());
            add_comma = true;
        }
        cout << "}\n";
        break;
    case ondemand::json_type::number:
        // assume it fits in a double
        cout << element.get_double();
        break;
    case ondemand::json_type::string:
        // get_string() would return escaped string, but
        // we are happy with unescaped string.
        cout << "\"" << element.get_raw_json_string() << "\"";
        break;
    case ondemand::json_type::boolean:
        cout << element.get_bool();
        break;
    case ondemand::json_type::null:
        // We check that the value is indeed null
        // otherwise: an error is thrown.
        if (element.is_null()) {
            cout << "null";
        }
        break;
    }
}

int main(void) 
{
    ondemand::parser parser;
    padded_string json = padded_string::load("C:\\Users\\rchowd13\\Downloads\\twitter.json");
    ondemand::document tweets = parser.iterate(json);
    std::cout << uint64_t(tweets["search_metadata"]["count"]) << " results." << std::endl;
    basics_treewalk();
    std::cout << std::endl;
}

// Run program: Ctrl + F5 or Debug > Start Without Debugging menu
// Debug program: F5 or Debug > Start Debugging menu

// Tips for Getting Started: 
//   1. Use the Solution Explorer window to add/manage files
//   2. Use the Team Explorer window to connect to source control
//   3. Use the Output window to see build output and other messages
//   4. Use the Error List window to view errors
//   5. Go to Project > Add New Item to create new code files, or Project > Add Existing Item to add existing code files to the project
//   6. In the future, to open this project again, go to File > Open > Project and select the .sln file
