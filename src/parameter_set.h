// const char* time_stamp = "$Date: 2008-03-12 11:44:19 +1300 (Wed, 12 Mar 2008) $\n";
// const char* parameter_set_id = "$Id: parameter_set.h 1877 2008-03-11 22:44:19Z fud $\n";

#if !defined(PARAMETER_SET)
#define PARAMETER_SET

//############################## PARAMETER SETS ##############################
#include "dictionary.h"

//////////////////////////////////////////////////////////////////////////////////
template<CDVM> class Parameter_set{

public:
  void read_file(const std::string& filename, std::string file);
  int get_bool(const std::string& s, const int default_val = -999);
  int  get_int(const std::string& s, const int default_val = -999);
  double get_constant(const std::string& s, const double default_val = -999);
  DOUBLE get_estimable(const std::string& s, const DOUBLE& default_val = -999);
 
  dvector get_constant_vector(const std::string& s, const dvector& default_val = dvector("{-999}"));
  VECTOR get_estimable_vector(const std::string& s, const VECTOR& default_val = VECTOR("{-999}"));
  std::string get_string(const std::string& s, const std::string& default_val = "don't use default");
  std::vector<std::string> get_vector_of_strings(const std::string& s,
          const std::vector<std::string>& default_val = std::vector<std::string>(1,"don't use default"));
  int present(const std::string& s);
  int get_command_count(const std::string& s);
  std::vector<std::string> get_command_labels(const std::string& s);
  void empty();
  void put_int(std::string name, int i);
  void put_constant(std::string name, double d);
  void put_constant_vector(std::string name, const dvector& v);
  void put_estimable(std::string name, DOUBLE d);
  void put_estimable_vector(std::string name, const VECTOR& v);
  void put_string(std::string name, const std::string& s);
  void put_vector_of_strings(std::string name, std::vector<std::string>& vs);
  std::map<std::string,int> parameters_accessed;
  std::vector<std::string> get_unused(ostream& out = cout);
  void extract_subcommands_of_command(Parameter_set<DVM>& to, std::string command, std::string label);
  void dump_as_subcommands(ostream &o);
  void print(ostream& out = cout);
  Parameter_set(const Parameter_set& p){fatal("never copy-construct a Parameter_set");}
  Parameter_set();
  ~Parameter_set();
  Dictionary& dictionary() {return dict;}
public:
  std::map<std::string,std::string> strings;
  // contains all string data, and any numeric data stored as strings
  std::map<std::string,DOUBLE> doubles;
  std::map<std::string,VECTOR> vectors;
  // these three members contain any data stored in numeric form
  std::map<std::string,int> command_counts;
  void update_command_counts(std::string& name);
  Dictionary dict; // NOTE: added by GJM
};

void decompose(const std::string &parname, std::string &command, std::string &label, std::string &subcommand);
std::string decompose_into_words(const std::string &parname);

int isws(const std::string &s);

template<CDVM>
std::string check_parname(std::string& parname, Parameter_set<DVM>& p, Parameter_set<DVM>& e, std::string source, std::vector<std::string>& permitted_types);
template<CDVM>
std::string check_userparname(std::string& parname, Parameter_set<DVM>& p, std::string source, string& label);
template<CDVM>
std::string check_sysparname(std::string& parname, Parameter_set<DVM>& p, Parameter_set<DVM>& e, std::string source);

//############################## END OF PARAMETER_SET.h ##############################
#endif
