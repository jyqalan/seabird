// const char* time_stamp = "$Date: 2008-02-29 10:56:34 +1300 (Fri, 29 Feb 2008) $\n";
// const char* penalties_id = "$Id: penalties.h 1869 2008-02-28 21:56:34Z fud $\n";

#if !defined(PENALTIES)
#define PENALTIES

//############################## PENALTIES ##############################
#include "parameter_set.h"

// Forward declarations
template<CDVM> class Basic_population_section;
template<CDVM> class Qs;

///////////////////////////////////////////////////////////////////////////
template<CDVM>
class Penalty{
  // Abstract class used to represent some form of penalty. Actual penalties
  //  belong to classes derived from class Penalty. class Penalties contains
  //  a vector of pointers to Penalty.
public:
  virtual int is_catch_limit_penalty(std::string& _fishery_name){ return 0;}
  std::string label;
  virtual void set_request_parameters(Parameter_set<DVM>& p){}
  virtual DOUBLE evaluate(Basic_population_section<DVM>& popn, Parameter_set<DVM>& p,
                          Qs<DVM>& qs) = 0;
  virtual void print(ostream& out = cout) = 0;
  Penalty(const std::string& _label);
};

template<CDVM>
class Penalties{
  // There are several different types of penalty. This is a holding object for all the Penalties
  //  used in the model. 'pen' contains pointers to the 'class Penalty' objects.
  // First use set_request_parameters() to get the requests for outputs from the population section,
  //  then call population_section.set_requests(), then after the population section has been run,
  //  use evaluate() to calculate the values of all the penalties, and dump them in 'values'.
  // evaluate() needs to be passed all the objects which could potentially be penalised.
  //  As new penalties are added, you will need to add new objects to this argument list,
  //  and hence to the argument list of Penalty::evaluate and those of all the classes
  //  derived from Penalty.
public:
  std::vector<Penalty<DVM>*> pen;
  std::vector<DOUBLE> values;
  void set_request_parameters(Parameter_set<DVM>& p);
  void evaluate(Basic_population_section<DVM>& popn, Parameter_set<DVM>& p,
                Qs<DVM>& qs);
  DOUBLE total();
  void print(int print_values, ostream& out = cout);
  Penalties(Parameter_set<DVM>& e);
  ~Penalties();
};


template<CDVM>
class Catch_limit_penalty : public Penalty<DVM>{
  // Penalty on the sum of squares of (actual catch - specified catch), optionally on the log scale,
  // for a single fishery.
  // The penalty is set to 0 unless some fishing pressure limit has been exceeded
  //   (which can be for a different fishery).
public:
  int is_catch_limit_penalty(std::string& _fishery_name){_fishery_name = fishery_name; return 1;}
  void set_request_parameters(Parameter_set<DVM>& p);
  DOUBLE evaluate(Basic_population_section<DVM>& popn, Parameter_set<DVM>& p,
                  Qs<DVM>& qs);
  void print(ostream& out = cout);
  Catch_limit_penalty(Parameter_set<DVM>& e, int penalty_no);
private:
  int log_scale;            // if nonzero, calculate sum of squares on the log-scale
  double multiplier;        // multiply the penalty by this constant
  std::string fishery_name; // the name of the fishery to be penalised
};


template<CDVM>
class Similar_qs_penalty : public Penalty<DVM>{
  // Penalty on the square of (log(q1) - log(q2)).
  // Encourages the q's to be similar.
  // Places no requests.
public:
  DOUBLE evaluate(Basic_population_section<DVM>& popn, Parameter_set<DVM>& p,
                  Qs<DVM>& qs);
  void print(ostream& out = cout);
  Similar_qs_penalty(Parameter_set<DVM>& e, int penalty_no);
private:
  double multiplier;             // multiply the penalty by this constant
  std::string q1_name, q2_name;  // names of the two q's
  std::string q_method;          // 'free' or 'nuisance'
};

template<CDVM>
class Ratio_qs_penalty : public Penalty<DVM>{
  // Penalty on the ratio of q1/q2).
  // Places no requests.
public:
  DOUBLE evaluate(Basic_population_section<DVM>& popn, Parameter_set<DVM>& p,
                  Qs<DVM>& qs);
  void print(ostream& out = cout);
  Ratio_qs_penalty(Parameter_set<DVM>& e, int penalty_no);
private:
  double mu;                     // mu for lognormal
  double cv;                     // cv for lognormal
  double sigma;                  // sd for lognormal
  std::string q1_name, q2_name;  // names of the two q's
  std::string q_method;          // 'free' or 'nuisance'
};

template<CDVM>
class derived_parameter_penalty : public Penalty<DVM>{
  // Penalty on the sum of squares of (actual catch - specified catch), optionally on the log scale,
  // for a single fishery.
  // The penalty is set to 0 unless some fishing pressure limit has been exceeded
  //   (which can be for a different fishery).
public:
  int is_derived_parameter_penalty(std::string& _derived_parameter_name){_derived_parameter_name = derived_parameter_name; return 1;}
  DOUBLE evaluate(Basic_population_section<DVM>& popn, Parameter_set<DVM>& p,
                  Qs<DVM>& qs);
  void print(ostream& out = cout);
  derived_parameter_penalty(Parameter_set<DVM>& e, int penalty_no);
private:
  double multiplier;        // multiply the penalty by this constant
  std::string derived_parameter_name; // the name of the fishery to be penalised
};

//############################## END OF PENALTIES.h ##############################
#endif
