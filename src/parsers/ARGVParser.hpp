#ifndef _ARGV_PARSER_HPP_
/*******************************************************************************
 * ARGVParser.hpp v1.0 public domain argv parser (no warranty implied; use at your own risk)
 * 
 * /!\ Limitations  : this code uses the standard library <iostream> and <string> headers
 *                  : this code doesn't support array argument lists
 *                  : command name size must be under 15 char long
 *                  : treat unknown argument as parse error
 *    
 * /!\ Note         : the API provided is the same of kgflags.h
 *                  : you can 
 * 
 * Public API is provided below
 * Private implementation is provided and could be acces by a define guard :
 *      #define ARGV_PARSER_IMPLEMENTATION
 * Just add this define in *one* C++ file to create the implementation before you include this file   
 *  
 * // i.e. it should look like this:
 *      #include ...
 *      #define ARGV_PARSER_IMPLEMENTATION
 *      #include "ARGVParser.h"
 *
 * You can also set the argument maximum number by defining MAX_ARGUMENTS before including this file
 *      #define ARGV_PARSER_IMPLEMENTATION
 *      #define MAX_ARGUMENTS 50
 *      #include "ARGVParser.h"
 * 
 *******************************************************************************
 *** USAGE :
 **************
 * You have to first list your expected arguments (don't prepend -- before name) 
 * (pointer to the variable, default_value, command_name, command_description, boolean_required) 
 * 
 * for boolean : you can use the --booleanflag or --no-booleanflag argument 
 * 
 *  int main(int argc, char* argv[])
 *  {   
 *      std::string arg_filename;
 *      bool arg_boolean;
 *      int arg_val;
 * 
 *      command_parse_string(&arg_filename,"","filename","Example file (.txt)",true);
 *      command_parse_integer(&arg_val,0,"value","Number of steps in stairs",true);
 *      command_parse_boolean(&arg_boolean,false,"filter","LowFiltering",false);
 *
 *
 *      if(!command_parse(argc,argv))
 *      {
 *          command_print_usage();
 *          command_print_errors();
 *          return(1);
 *      }
 *      
 *      // after this line all variable "arg_" have been set with a value or a default one 
 *      // some warning could have been sent in the standard output 
 *      
 *      
 *      //...
 *      //...
 *      //...
 *      
 *      // some correct command is :
 *      // $ main.exe --filename directory/file.txt --value 5 
 *      // $ main.exe --filename directory/file.txt --value 5 --filter
 *      // $ main.exe --filename directory/file.txt --value 5 --no-filter
 *      return(0);
 *  }
 * 
 * 
 ******************************************************************************** 
 *** Contributors : Arthur Cavalier
 *******************************************************************************/ 
#define _ARGV_PARSER_HPP_

#include <iostream> //- std :: string

void command_parse_string(std::string* value, const std::string & default_value, const std::string & name, const std::string & comment, bool required);
void command_parse_double(double* value, const double& default_value, const std::string & name, const std::string & comment, bool required);
void command_parse_boolean(bool* value, const bool& default_value, const std::string & name, const std::string & comment, bool required);
void command_parse_float(float* value, const float& default_value, const std::string & name, const std::string & comment, bool required);
void command_parse_integer(int* value, const int& default_value, const std::string & name, const std::string & comment, bool required);

bool command_parse(int argc, char* argv[]);
void command_print_errors();
void command_print_usage();


#endif/*_ARGV_PARSER_HPP_*/





//==========================================================================================================
//==========================================================================================================
//==========================================================================================================
#ifdef  ARGV_PARSER_IMPLEMENTATION

#ifndef MAX_ARGUMENTS
    #define MAX_ARGUMENTS 20
#endif/*MAX_ARGUMENTS*/

const size_t MAX_ARGUMENT_CHAR = 20; 
#include <string> //- std :: to_string

enum class _argv_type
{
    is_string   = (1<<0),
    is_integer  = (1<<1),
    is_boolean  = (1<<2),
    is_float    = (1<<3),
    is_double   = (1<<4)
};

struct _argv_flag
{
    std::string     name;
    std::string     comment;
    _argv_type      type        = _argv_type::is_string;
    bool            required    = false;
    bool            consumed    = false;

    union 
    {
        std::string *val_str;
        int         *val_int;
        float       *val_flt;
        double      *val_dbl;
        bool        *val_bool;
    } value = {nullptr};

};

struct _argv_parser_state
{
    _argv_flag flags[MAX_ARGUMENTS];

    std::string usage           = "";
    std::string errors          = "";
    int         args            = 0;
    int         args_requir     = 0;
};
static _argv_parser_state _argv_state;

//-----------------------------------------------------------
//-- Private API --------------------------------------------
//-----------------------------------------------------------
bool _argv_test_boolean(std::string arg_com, int index)
{
    std::string with_boolean = _argv_state.flags[index].name;
    std::string without_boolean("--no-");
    without_boolean.append(_argv_state.flags[index].name,2,std::string::npos);

    if(arg_com == with_boolean)
    {
        *(_argv_state.flags[index].value.val_bool)  = true;
        return(true);
    }
    else if(arg_com == without_boolean)
    {
        *(_argv_state.flags[index].value.val_bool)  = false;
        return(true);
    }

    return(false);
}

void _argv_update_usage(std::string type, std::string default_value, int id, bool required)
{
    std::string fill_str(MAX_ARGUMENT_CHAR-_argv_state.flags[id].name.length(), ' ');

    _argv_state.usage += "\t" +  _argv_state.flags[id].name + fill_str + "\t (" ;
    if(required)
    {
        _argv_state.usage += "required : " + type + ")\t : \t";
        _argv_state.args_requir++;
    }
    else 
    {
        _argv_state.usage += "optional : " + type + ")\t : \t";
    }
    _argv_state.usage += _argv_state.flags[id].comment +"\n";


    if(!required)
        _argv_state.usage += "\t\t\t\t ( Default : " + default_value + " )\n";
    else 
        _argv_state.usage += "\n";
}

int _argv_find_command(std::string arg_com)
{
    for(int i=0; i<_argv_state.args; i++)
    {
        if( (_argv_state.flags[i].type == _argv_type::is_boolean) != 0 )
        {
            if(_argv_test_boolean(arg_com,i))
            {
                return(i);
            }
        }
        else 
        {
            if(arg_com == _argv_state.flags[i].name)
            {
                return(i);
            }
        }
    }
    return(-1);
}

bool _argv_parse_arguments(int argc, char* argv[])
{
    for(int i=1; i<argc; i++)
    {
        std::string arg_command(argv[i]);
        int index = _argv_find_command(arg_command);
        
        if(index==(-1)) 
        {
            _argv_state.errors += "\t" + arg_command + " is not a valid argument\n";
            return(false);
        }

        if(_argv_state.flags[index].consumed) 
        {
            _argv_state.errors += "\t Argument :" + arg_command + " is already consumed\n";
            return(false);
        }

        _argv_type type = _argv_state.flags[index].type;

        if( (i+1) >= argc && (type != _argv_type::is_boolean) ) 
        {
            _argv_state.errors += "\t Missing value for :" + arg_command + "\n";
            return(false);
        }

        if( type == _argv_type::is_string )
        {
            std::string arg_str(argv[i+1]);
            *(_argv_state.flags[index].value.val_str) = arg_str;

            if( arg_str.find("--",0,2) != std::string::npos )
                std::cout << "WARNING: you may have consumed an argument as a string" << std::endl;
        }
        else if( (type == _argv_type::is_integer) != 0 )
        {
            int arg_int = std::atoi(argv[i+1]);
            *(_argv_state.flags[index].value.val_int) = arg_int;
        }
        else if( type == _argv_type::is_float )
        {
            float arg_float = (float) std::atof(argv[i+1]);
            *(_argv_state.flags[index].value.val_flt) = arg_float;
        }
        else if( type == _argv_type::is_double )
        {
            double arg_double = std::atof(argv[i+1]);
            *(_argv_state.flags[index].value.val_dbl) = arg_double;
        }
        else if( type == _argv_type::is_boolean ) //already check
        {;}

        if(_argv_state.flags[index].required)
            _argv_state.args_requir--;
        _argv_state.flags[index].consumed = true;

        if( type != _argv_type::is_boolean )
            i++;
    }

    if(_argv_state.args_requir != 0)
    {
        _argv_state.errors += "\t Missing required argument.\n";
        return(false);
    }

    return(true);
}


//-----------------------------------------------------------
//-- Public API ---------------------------------------------
//-----------------------------------------------------------
void command_parse_string(std::string* value, const std::string & default_value, const std::string & name, const std::string & comment, bool required)
{
    int current = _argv_state.args;
    _argv_state.flags[current].name             = std::string("--") + name;
    _argv_state.flags[current].required         = required;
    _argv_state.flags[current].value.val_str    = value;
    _argv_state.flags[current].comment          = comment;
    _argv_state.flags[current].consumed         = false;
    _argv_state.flags[current].type             = _argv_type::is_string;
    *value = default_value;
    _argv_state.args++;

    _argv_update_usage("string", default_value, current, required);    
}

void command_parse_integer(int* value, const int& default_value, const std::string & name, const std::string & comment, bool required)
{
    int current = _argv_state.args;
    _argv_state.flags[current].name             = std::string("--") + name;
    _argv_state.flags[current].required         = required;
    _argv_state.flags[current].value.val_int    = value;
    _argv_state.flags[current].comment          = comment;
    _argv_state.flags[current].consumed         = false;
    _argv_state.flags[current].type             = _argv_type::is_integer;
    *value = default_value;
    _argv_state.args++;

    _argv_update_usage("integer", std::to_string(default_value), current, required);
}

void command_parse_boolean(bool* value, const bool& default_value, const std::string & name, const std::string & comment, bool required)
{
    int current = _argv_state.args;
    _argv_state.flags[current].name             = std::string("--") + name;
    _argv_state.flags[current].required         = required;
    _argv_state.flags[current].value.val_bool   = value;
    _argv_state.flags[current].comment          = comment;
    _argv_state.flags[current].consumed         = false;
    _argv_state.flags[current].type             = _argv_type::is_boolean;
    *value = default_value;
    _argv_state.args++;

    _argv_update_usage("boolean", (default_value ? "true" : "false"), current, required);
}

void command_parse_float(float* value, const float& default_value, const std::string & name, const std::string & comment, bool required)
{
    int current = _argv_state.args;
    _argv_state.flags[current].name             = std::string("--") + name;
    _argv_state.flags[current].required         = required;
    _argv_state.flags[current].value.val_flt    = value;
    _argv_state.flags[current].comment          = comment;
    _argv_state.flags[current].consumed         = false;
    _argv_state.flags[current].type             = _argv_type::is_float;
    *value = default_value;
    _argv_state.args++;

    _argv_update_usage("float", std::to_string(default_value), current, required);
}

void command_parse_double(double* value, const double& default_value, const std::string & name, const std::string & comment, bool required)
{
    int current = _argv_state.args;
    _argv_state.flags[current].name             = std::string("--") + name;
    _argv_state.flags[current].required         = required;
    _argv_state.flags[current].value.val_dbl    = value;
    _argv_state.flags[current].comment          = comment;
    _argv_state.flags[current].consumed         = false;
    _argv_state.flags[current].type             = _argv_type::is_double;
    *value = default_value;
    _argv_state.args++;

    _argv_update_usage("double", std::to_string(default_value), current, required);
}

bool command_parse(int argc, char* argv[])
{
    if( (!argv) || (argc < 1) )
    {
        _argv_state.errors = "Error : Missing arguments\n";
        return(false);
    }

    _argv_state.usage  = std::string(argv[0]) + " :\n" + _argv_state.usage ; 
    _argv_state.errors = "\nErrors:\n"; 
    return(_argv_parse_arguments(argc, argv));
}

void command_print_usage()
{
    std::cout << _argv_state.usage << std::endl;
}

void command_print_errors()
{
    std::cout << _argv_state.errors << std::endl;
}


#endif/*ARGV_PARSER_IMPLEMENTATION*/


