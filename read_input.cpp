#include "read_input.h"

void ReadInput::read_lines(const std::string &rules_file_path)
{
    std::string line;
    std::ifstream file(rules_file_path);
    if (file.is_open())
    {
        while (std::getline(file, line))
        {
            std::string name_of_regular;
            for (int i = 0; i < line.size(); i++)
            {
                if (line[i] == '{')
                {
                    get_keywords(line, i + 1);
                    break;
                }
                else if (line[i] == '[')
                {
                    get_punctuations(line, i + 1);
                    break;
                }
                else if (line[i] == '=')
                {
                    get_reg_def(line, i + 1, name_of_regular);
                    break;
                }
                else if (line[i] == ':')
                {
                    evaluate_expression(line, i + 1, name_of_regular, true);
                    break;
                }
                else
                {
                    if (line[i] != ' ')
                    {
                        name_of_regular += line[i];
                    }
                }
            }
        }
    }
    file.close();
    finalize();
}

void ReadInput::get_keywords(std::string &line, int i)
{
    std::string key;
    while (line[i] != '}')
    {
        if (line[i] != ' ')
        {
            key += line[i];
        }
        else
        {
            if (!key.empty())
                Keywords.insert(key);
            key = "";
        }
        i++;
    }
    if (!key.empty())
        Keywords.insert(key);
}

void ReadInput::get_punctuations(std::string &line, int i)
{
    std::string key;
    while (line[i] != ']')
    {
        if (line[i] != ' ' && line[i] != '\\')
        {
            key += line[i];
        }
        else
        {
            if (!key.empty())
                Punctuations.insert(key);
            key = "";
        }
        i++;
    }
    if (!key.empty())
        Punctuations.insert(key);
}

void ReadInput::reset_word(std::string &word, std::stack<NFA *> &operands)
{
    if (regular_definitions.find(word) != regular_definitions.end())
    {
        operands.push(regular_definitions[word]);
    }
    else
    {
        if (!word.empty())
        {
            operands.push(utilities::build_NFA(word));
        }
    }
    word = "";
}

void ReadInput::remove_char_with_space(std::string &inputString, char c)
{
    std::string targetString(1, c); // Convert char to string
    size_t pos = 0;
    while ((pos = inputString.find(targetString + " ", pos)) != std::string::npos)
    {
        inputString.replace(pos, 2, targetString);
        pos += 1;
    }
    pos = 0;
    while ((pos = inputString.find(" " + targetString, pos)) != std::string::npos)
    {
        inputString.replace(pos, 2, targetString);
        pos += 1;
    }
}

void ReadInput::evaluate_expression(std::string &line, int start_index, std::string &name, bool type)
{
    while (line[start_index] == ' ')
        start_index++;
    remove_char_with_space(line, '|');
    remove_char_with_space(line, '(');
    remove_char_with_space(line, ')');
    std::string word;
    std::stack<NFA *> operands;
    std::stack<char> operators;
    for (int i = start_index; i < line.size(); i++)
    {
        if (line[i] == '|')
        {
            reset_word(word, operands);
            while (!operators.empty() && (operators.top() == '*' || operators.top() == '+' || operators.top() == '&'))
            {
                do_one_operation(operands, operators);
            }
            operators.push(line[i]);
        }
        else if (line[i] == '*' || line[i] == '+')
        {
            reset_word(word, operands);
            operators.push(line[i]);
        }
        else if (line[i] == '\\')
        {
            i++;
            if (line[i] == 'L')
            {
                if (word.empty())
                {
                    operands.push(utilities::build_empty_NFA());
                }
            }
            else
            {
                word += line[i];
            }
        }
        else if (line[i] == '(')
        {
            reset_word(word, operands);
            operators.push('&');
            operators.push(line[i]);
        }
        else if (line[i] == ')')
        {
            reset_word(word, operands);
            while (!operators.empty() && operators.top() != '(')
            {
                do_one_operation(operands, operators);
            }
            operators.pop();
            if (i + 1 < line.size() && line[i + 1] != '|' && line[i + 1] != '*' && line[i + 1] != '+')
            {
                operators.push('&');
            }
        }
        else if (line[i] == ' ')
        {
            reset_word(word, operands);
            while (!operators.empty() && (operators.top() == '*' || operators.top() == '+'))
            {
                do_one_operation(operands, operators);
            }
            operators.push('&');
        }
        else
        {
            word += line[i];
        }
    }
    reset_word(word, operands);
    while (!operators.empty())
    {
        do_one_operation(operands, operators);
    }
    if (operands.size() != 1)
    {
        std::cerr << "Assertion failed: nfa1.end_node != nullptr && nfa2.start_node != nullptr\n";
        abort();
    }
    operands.top()->name = name;
    operands.top()->end_node->types.insert(name);
    if (type)
    {
        regular_expressions[name] = operands.top();
    }
    else
    {
        regular_definitions[name] = operands.top();
    }
}

void ReadInput::do_one_operation(std::stack<NFA *> &operands, std::stack<char> &operators)
{
    char op = operators.top();
    operators.pop();
    NFA *nfa1 = operands.top();
    operands.pop();
    NFA *nfa;
    if (op == '&' || op == '|')
    {
        NFA *nfa2 = operands.top();
        operands.pop();
        if (op == '&')
        {
            nfa = utilities::concat_NFA(nfa1, nfa2);
        }
        if (op == '|')
        {
            nfa = utilities::or_NFA(nfa1, nfa2);
        }
    }
    else if (op == '*')
    {
        nfa = utilities::star_NFA(nfa1);
    }
    else if (op == '+')
    {
        nfa = utilities::plus_NFA(nfa1);
    }
    operands.push(nfa);
}

void ReadInput::get_reg_def(std::string line, int index, std::string name)
{
    size_t found = line.find('-');
    if (found != std::string::npos)
    {
        std::vector<char> splitted;
        std::vector<NFA *> nfas;
        for (int i = index; i < line.size(); i++)
        {
            if (line[i] != ' ')
            {
                splitted.push_back(line[i]);
            }
        }
        for (int i = 1; i < splitted.size(); i += 2)
        {
            if (splitted[i] == '-')
            {
                Node *s = new Node(false);
                Node *e = new Node(true);
                for (char x = splitted[i - 1]; x <= splitted[i + 1]; x++)
                {
                    s->add_next_node(x, e);
                }
                NFA *nfa = new NFA(s, e);
                nfa->node_map[s->id] = s;
                nfa->node_map[e->id] = e;
                nfas.push_back(nfa);
            }
            else if (splitted[i] == '|')
            {
                continue;
            }
        }
        if (nfas.size() == 1)
        {
            nfas[0]->name = name;
            nfas[0]->end_node->types.insert(name);
            regular_definitions[name] = nfas[0];
        }
        else
        {
            NFA *result = utilities::or_NFA(nfas[0], nfas[1]);
            result->name = name;
            for (int n = 2; n < nfas.size(); n++)
            {
                result = utilities::or_NFA(result, nfas[n]);
            }
            result->end_node->types.insert(name);
            regular_definitions[name] = result;
        }
    }
    else
    {
        evaluate_expression(line, index + 1, name, false);
    }
}

void ReadInput::finalize()
{
    std::vector<NFA *> all_nfa;
    all_nfa.reserve(regular_expressions.size());
    for (const auto &r : regular_expressions)
    {
        all_nfa.push_back(r.second);
    }
    routing_nfa = utilities::or_all_NFAs(all_nfa);
}
