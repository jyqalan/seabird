// const char* time_stamp = "$Date: 2008-07-30 10:40:43 +1200 (Wed, 30 Jul 2008) $\n";
// const char* population_processes_id = "$Id: population_processes.h 1907 2008-07-29 22:40:43Z fud $\n";

#if !defined(POPULATION_PROCESSES)
#define POPULATION_PROCESSES

#include "parameter_set.h"
//############################## INDIVIDUAL POPULATION PROCESSES ##############################

/////////////////////////////////////////////////////////////////////////////////////////////
template<CDVM> class Basic_state;
template<CDVM> class Basic_requests;
template<CDVM> class Basic_results;
template<CDVM> class Selectivity;

template<CDVM>
class Randomiser{
  // An abstract class, used for randomising Base_parameters in projects.
  // The key function is 'apply' which returns a randomised set of values, given
  //  a random number seed.
  // Concrete Randomiser classes should be constructed from the population Parameter_set,
public:
  virtual void apply(VECTOR& v, int first_random_index, long seed) = 0;
  virtual void set(const VECTOR& values)=0;
  virtual void print(ostream& out = cout) = 0;
  virtual ~Randomiser(){};
  std::string command;
};

template<CDVM>
class Lognormal_randomiser : public Randomiser<DVM>{
  // Randomise Base_parameters using the lognormal distribution
  //  with a specified standard deviation on the log scale (sigma_r)
  //  and an optional lag-1 autocorrelation on the log scale (rho).
public:
  void apply(VECTOR& v, int first_random_index, long seed);
  void print(ostream& out = cout);
  void set(const VECTOR& values) {};
  Lognormal_randomiser(Parameter_set<DVM>& p, const std::string& command,const std::string& what_it_is);
private:
  double sigma_r, rho, mean_on_linear_scale, mean_on_log_scale;
};

template<CDVM>
class Normal_randomiser : public Randomiser<DVM>{
  // Randomise Base_parameters using the lognormal distribution
  //  with a specified standard deviation on the log scale (sigma_r)
  //  and an optional lag-1 autocorrelation on the log scale (rho).
public:
  void apply(VECTOR& v, int first_random_index, long seed);
  void print(ostream& out = cout);
  void set(const VECTOR& values) {};
  Normal_randomiser(Parameter_set<DVM>& p, const std::string& command,const std::string& what_it_is);
private:
  double sigma_r, rho, mean;
};


template<CDVM>
class Empirical_randomiser : public Randomiser<DVM>{
public:
  void apply(VECTOR& v, int first_random_index, long seed);
  void print(ostream& out = cout);
  void set(const VECTOR& values);
  Empirical_randomiser(Parameter_set<DVM>& p,const std::string& command,const std::string& what_it_is,const VECTOR& original_values,const dvector index_range);
  ~Empirical_randomiser();
private:
  dvector *resample_from;
  dvector index_range;
};

template<CDVM>
class Average_randomiser : public Randomiser<DVM>{
public:
  void apply(VECTOR& v, int first_random_index, long seed);
  void print(ostream& out = cout);
  void set(const VECTOR& values);
  Average_randomiser(Parameter_set<DVM>& p,const std::string& command,const std::string& what_it_is,const VECTOR& original_values,const dvector index_range);
  ~Average_randomiser();
private:
  dvector *resample_from;
  dvector index_range;
};

template<CDVM>
class Specified_randomiser : public Randomiser<DVM>{
public:
  void apply(VECTOR& v, int first_random_index, long seed);
  void print(ostream& out = cout);
  void set(const VECTOR& values) {};
  Specified_randomiser(Parameter_set<DVM>& p,const std::string& command,const std::string& what_it_is,const VECTOR& specified_values);
  ~Specified_randomiser();
private:
  dvector *specified_values;
};

template<CDVM>
class Fixed_randomiser : public Randomiser<DVM>{
public:
  void apply(VECTOR& v, int first_random_index, long seed);
  void print(ostream& out = cout);
  void set(const VECTOR& values);
  Fixed_randomiser(Parameter_set<DVM>& p,const std::string& command,const std::string& what_it_is,const VECTOR& original_values,int fixed_index);
  ~Fixed_randomiser();
private:
  dvector *resample_from;
  int fixed_index;
};


template<CDVM>
class Basic_transition{
private:
public:
  int apply(Basic_state<DVM>& s, int year,Parameter_set<DVM>& p,Basic_requests<DVM>* requests = 0, Basic_results<DVM>* results = 0);
  void print(Basic_state<DVM>& s, ostream& out);
  MATRIX get_transition_at_class(Basic_state<DVM>& s,int year, int step=-1);
  VECTOR get_transition_parameters(Basic_state<DVM>& s,int year, int step=-1);
  int is_transition_time_varying(Basic_state<DVM>& s);
  Basic_transition(Parameter_set<DVM>& p, Basic_state<DVM>& s, int step);
  ~Basic_transition();
  int step;
  dvector parameter_map;
  VECTOR* parameters;
  vector<string> parameter_names;      
  std::vector<int> is_base_parameters;
  std::vector<std::string> base_parameter_labels;
  Parameter_set<DVM>* p;
};

template<CDVM>
class Basic_recruitment{
public:
  void print(Basic_state<DVM>& s, ostream& out);
  int apply(Basic_state<DVM>& s, int year,Parameter_set<DVM>& p,Basic_requests<DVM>* requests = 0, Basic_results<DVM>* results = 0);
  VECTOR get_recruitment_at_class(Basic_state<DVM>& s,int year, int step=-1);
  int is_recruitment_time_varying(Basic_state<DVM>& s);
  Basic_recruitment(Parameter_set<DVM>& p, Basic_state<DVM>& s, int step);
  ~Basic_recruitment();
  vector<string> classes;
  vector<string> parameter_names;
  int step;
  Parameter_set<DVM>* p;
};

template<CDVM>
class Mortality{
public:
  virtual int apply(Basic_state<DVM>& s, int year,Parameter_set<DVM>& p,Basic_requests<DVM>* requests = 0, Basic_results<DVM>* results = 0) = 0;
  virtual void print(Basic_state<DVM>& s, ostream& out) = 0;
  virtual ~Mortality(){};
  virtual VECTOR get_survival_at_class(Basic_state<DVM>& s,int year, int step=-1) = 0;
  virtual VECTOR get_survival_parameters(Basic_state<DVM>& s,int year, int step=-1) = 0;
  virtual void randomise(long seed) = 0;
  virtual int survival_parameters_defined(){return 0;};
  virtual int is_survival_time_varying(Basic_state<DVM>& s)=0;
  double surv_prop;
  int step; 
};

template<CDVM>
class No_mortality : public Mortality<DVM>{
public:
  int apply(Basic_state<DVM>& s, int year,Parameter_set<DVM>& p,Basic_requests<DVM>* requests = 0, Basic_results<DVM>* results = 0);
  No_mortality(Parameter_set<DVM>& p, Basic_state<DVM>& s, int step);
  void print(Basic_state<DVM>& s, ostream& out);
  VECTOR get_survival_at_class( Basic_state<DVM>& s,int year, int step=-1);
  VECTOR get_survival_parameters( Basic_state<DVM>& s,int year, int step=-1);
  int is_survival_time_varying(Basic_state<DVM>& s);
  void randomise(long seed) {};

};

template<CDVM>
class Natural_only_by_element : public Mortality<DVM>{
public:
  int apply(Basic_state<DVM>& s, int year,Parameter_set<DVM>& p,Basic_requests<DVM>* requests = 0, Basic_results<DVM>* results = 0);
  void print(Basic_state<DVM>& s, ostream& out);
  Natural_only_by_element(Parameter_set<DVM>& p, Basic_state<DVM>& s, int step, const dvector& surv_props);
  ~Natural_only_by_element();
  VECTOR get_survival_at_class( Basic_state<DVM>& s,int year, int step=-1);
  VECTOR get_survival_parameters( Basic_state<DVM>& s,int year, int step=-1);
  int is_survival_time_varying(Basic_state<DVM>& s);
  int survival_parameters_defined() {return 1;};
  Parameter_set<DVM>* p;
private:
  // parameter mapping for natural mortality
  dvector parameter_map;
  VECTOR* parameters;
  vector<string> parameter_names; 
  std::vector<int> is_base_parameters;
  std::vector<std::string> base_parameter_labels;
  void randomise(long seed) {};

};

template<CDVM>
class Basic_fisheries : public Mortality<DVM>{
public:
  int apply(Basic_state<DVM>& s, int year,Parameter_set<DVM>& p,Basic_requests<DVM>* requests = 0, Basic_results<DVM>* results = 0);
  void print(Basic_state<DVM>& s, ostream& out);
  Basic_fisheries(Parameter_set<DVM>& p, Basic_state<DVM>& s, int step,const dvector& surv_props,
                  const dvector& fishery_times, const std::vector<std::string>& fishery_names,
                  map<string,Selectivity<DVM>*>& all_selectivities, map<string,double>& fishery_initial_mortalities);
  ~Basic_fisheries();
  VECTOR get_survival_at_class(Basic_state<DVM>& s,int year, int step=-1);
  VECTOR get_survival_parameters(Basic_state<DVM>& s,int year, int step=-1);
  int is_survival_time_varying(Basic_state<DVM>& s);
  int survival_parameters_defined() {return 1;};
  void randomise(long seed);
  Parameter_set<DVM>* p; 
private:
  // parameter mapping for natural mortality
  dvector parameter_map;
  VECTOR* parameters;
  vector<string> parameter_names; 
  std::vector<int> is_base_parameters;
  std::vector<std::string> base_parameter_labels;

  std::vector<VECTOR> bycatches_or_effort_times_q;
  std::vector<dvector> effort;
  std::vector<std::string> types;
  std::vector<std::string> names;
  std::vector<double> U_max;
  std::vector<Randomiser<DVM>*> randomise_bycatches_or_effort_times_q;
  std::vector<int> first_random_years;
  std::vector<double> initial_mortalities;
  int n_fisheries_this_step;
  std::vector<Selectivity<DVM>*> selectivities;
  // Temporary variables used in ::apply follow:
  DOUBLE Uobs_f, this_bycatch_or_effort_times_q;
  // Total survial including natural mortality and fishing mortality
  VECTOR T;
  int limit_exceeded;
  
};


template<CDVM>
class Basic_initialisation_data{
public:
  int initial_run;
  DOUBLE N0;
  int n_equilibrium;
  dvector* Ipartition;
  void print(Basic_state<DVM>& s, ostream& out);
  Basic_initialisation_data(Parameter_set<DVM>& p, Basic_state<DVM>& s);
  ~Basic_initialisation_data();
  VECTOR get_initialisation_at_class(Basic_state<DVM>& s,int year, int step=-1);
  VECTOR get_initialisation_parameters(Basic_state<DVM>& s,int year, int step=-1);
private:
  std::string command;
  dvector parameter_map;
  VECTOR* parameters;
  vector<string> parameter_names;      
  std::vector<int> is_base_parameters;
  std::vector<std::string> base_parameter_labels;

  
};



template<CDVM>
class Selectivity{
  // An object of class Selectivity .
  // The key function is get_selectivity_p_at_class() and get_selectivity_p_parameters which returns the 
  // current selectivity. 

public:
  VECTOR get_selectivity_at_class(Basic_state<DVM>& s,int year, int step=-1);
  VECTOR get_selectivity_parameters(Basic_state<DVM>& s,int year, int step=-1);
  int is_selectivity_time_varying(Basic_state<DVM>& s);
  void print(ostream& out = cout);
  std::string label;
  Selectivity(Parameter_set<DVM>& p, Basic_state<DVM>& s,const std::string& _label);
  ~Selectivity();
private:
  std::string command;
  // for Resight_p mapping
  dvector parameter_map;
  std::vector<std::string> parameter_names;
  VECTOR* parameters;
  // for each parameter in parameter_names, if it is a base_parameter,record its label.
  std::vector<int> is_base_parameters;
  std::vector<std::string> base_parameter_labels;
  Parameter_set<DVM>* p;
};


template<CDVM>
class Resight_p{
  // An object of class Resight_p can be shared by one or more mark_recapture observations.
  // The key function is get_resight_p_at_class() and get_resight_p_mapped_parameters which returns the 
  // current resight probabilities. 

public:
  VECTOR get_resight_p_at_class(Basic_state<DVM>& s,int year, int step=-1);
  VECTOR get_resight_p_parameters(Basic_state<DVM>& s,int year, int step=-1);
  int is_resight_p_time_varying(Basic_state<DVM>& s);
  void print(ostream& out = cout);
  std::string label;
  Resight_p(Parameter_set<DVM>& p, Basic_state<DVM>& s,const std::string& _label);
  ~Resight_p();
private:
  std::string command;
  // for Resight_p mapping
  dvector parameter_map;
  std::vector<std::string> parameter_names;
  VECTOR* parameters;
  // for each parameter in parameter_names, if it is a base_parameter,record its label.
  std::vector<int> is_base_parameters;
  std::vector<std::string> base_parameter_labels;
  Parameter_set<DVM>* p;
};



//############################## END OF POPULATION_PROCESSES.h ##############################
#endif
