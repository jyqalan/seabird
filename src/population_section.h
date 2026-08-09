// const char* time_stamp = "$Date: 2008-03-12 11:44:19 +1300 (Wed, 12 Mar 2008) $\n";
// const char* population_processes_id = "$Id: population_section.h 1877 2008-03-11 22:44:19Z fud $\n";

#if !defined(POPULATION_SECTION)
#define POPULATION_SECTION


#include "population_processes.h"
#include "output.h"

// Forward declarations
template<CDVM> class Basic_annual_cycle;
template<CDVM> class Base_parameter;
template<CDVM> class Derived_parameter;

/////////////////////////////////////////////////////////////////////////////////////
template<CDVM>
class Partition{
public:
  VECTOR partition;
  int n_cols;
  std::vector<string> col_names; 
  std::map<string,int> col_names_indices;
  std::map<int,string> col_indices_names;
  
  Partition(Parameter_set<DVM>& p);
  void initialise_partition();
  int valid_partition(std::string name);
  int valid_name_format(std::string name);
  int valid_index(int index);
  void average_partition(VECTOR& during, const VECTOR& before,
                         double proportion, const std::string& method);
  void print(ostream& out = cout);
  

};

template<CDVM>
class Basic_state : public Partition<DVM>{
public:      
  Basic_state(Parameter_set<DVM>& p,Parameter_set<DVM>& e);
  ~Basic_state();
  void randomise(long seed);
  void update_derived_parameters(int year,int step,Parameter_set<DVM>& p,Parameter_set<DVM>& e);
  void print(ostream& out = cout);
  vector<string> derived_parameter_names;
  map<string,Derived_parameter<DVM>*> derived_parameters; 
  vector<string> base_parameter_names;
  map<string,Base_parameter<DVM>*> base_parameters; 
  
};

template<CDVM>
class Basic_population_section{
public:
  Basic_state<DVM> state;
  Basic_annual_cycle<DVM> *annual_cycle;
  Basic_requests<DVM> requests;
  Basic_results<DVM> results;
  void set_requests(Parameter_set<DVM>& p);
  
  Print_requests* print_requests;
  void set_annual_cycle(Parameter_set<DVM>& p);
  void set_initial_state(int to,Parameter_set<DVM>& p,Parameter_set<DVM>& e);
  void run_model(int to,Parameter_set<DVM>& p,Parameter_set<DVM>& e);
  void print(ostream& out = cout);
  void randomise(long seed);
  Basic_population_section(Parameter_set<DVM>& p,Parameter_set<DVM>& e,Print_requests *_print_requests);
  ~Basic_population_section();
};

template<CDVM>
class Basic_annual_cycle{
public:
  void do_year(Basic_state<DVM>& s,int print_state_every_step, const std::string& type, 
                                 int year,Parameter_set<DVM>& p,Parameter_set<DVM>& e,
                                 Basic_requests<DVM>* requests = 0, Basic_results<DVM>* results = 0);
  int initial, current, final;
  int time_steps;
  int transition_time;
  int recruitment_time;
  int n_fisheries;
  dvector *surv_props;
  dvector *fishery_times;
  std::vector<std::string> selectivity_names;
  std::map<std::string,Selectivity<DVM>*> selectivities;
  std::vector<std::string> resight_p_names;
  std::map<std::string,Resight_p<DVM>*> resight_ps;
  std::vector<std::string> fishery_names;
  map<string,double> fishery_initial_mortalities;

  string midmortality_method;
  Basic_transition<DVM>* transition;
  Basic_recruitment<DVM>* recruitment;
  vector<Mortality<DVM>*> mortality;
  Basic_initialisation_data<DVM>* initialisation;


  VECTOR premortality_partition;
  VECTOR partmortality_partition;

  Basic_annual_cycle(Parameter_set<DVM>& p, Basic_state<DVM>& s);
  ~Basic_annual_cycle();
  int valid_step(int step);
  int valid_fishery(std::string fishery);
  int valid_selectivity(std::string selectivity);
  int valid_resight_p(std::string resight_p);
  void print(Basic_state<DVM>& s, ostream& out=cout);
  void randomise(long seed);
 
};

template<CDVM>
class Base_parameter{
// All user defined base parameters should be accessed through
// these objects. They are updated by Estimation_section::insert_free_parameters
// values should contain values for both modeled and 
// projected years; projected part should be filled later
// througth annual_cycle->randomise(); year_blocks is of 
// the same length as values; 
// 
public:
  std::string name;
  std::string label;
  VECTOR* values;
  int time_varying;
  dvector* year_blocks;
  dvector* model_year_blocks;  // for output request;
  dvector* future_year_blocks; // for output request;
  int first_random_year_block; // user defined for randomisation_method=="empiricla" and "lognormal"; otherwise set to current+1 

  Base_parameter(std::string _label,std::string _name,Parameter_set<DVM>& p);
  ~Base_parameter();
  DOUBLE get(int year);
  void set(VECTOR _values); // called in Estimation_section::insert_free_parameters;
  void randomise(long seed);
  void print(ostream& out = cout);
  Randomiser<DVM> *randomise_bp; 
  
};


template<CDVM>
class Derived_parameter{
public:
  string name;
  std::string label;
  VECTOR* values;
  string command;
  std::string formula;
  std::vector<std::string> ref_names;
  std::vector<std::string> ref_partitions;			// names of dependent partition
  std::vector<std::string> ref_sps;					// names of dependent system paramters
  std::vector<std::string> ref_bps;					// name of dependent base_paramters
  std::vector<std::string> ref_dps;					// name of dependent derived_paramters
  std::vector<int> ref_offsets;						// offset of dependent derived_paramters
  std::vector<std::string> ref_dps_offsets;			// name of dependent derived_paramters 
  std::vector<std::string> ref_sps_partypes;		// types of dependent system paramters

 
  int step;		
  int time_varying; // true and step > 0 if formula depends (recursively) on partition(s)
					// true and step = -1 if formula depends (recursively) on time_vary base_parameter(s)
					// false and step = -1 otherwise
  double lower_bound,upper_bound,r;
  DOUBLE pen;
  Derived_parameter(std::string _label,std::string _name,Parameter_set<DVM>& p);
  ~Derived_parameter();
  int is_time_varying(Derived_parameter<DVM>* root,Basic_state<DVM>& s);
  int what_is_step(Derived_parameter<DVM>* root,Parameter_set<DVM>& p,Basic_state<DVM>& s);
  void export_ref_names(Parameter_set<DVM>& p,Parameter_set<DVM>& e,Basic_state<DVM>& s);
  void initialise(int from,int to,Parameter_set<DVM>& p,Parameter_set<DVM>& e,Basic_state<DVM>& s);
  DOUBLE parse(int year,int step,Parameter_set<DVM>& p,Parameter_set<DVM>& e,Basic_state<DVM>& s);
  void set(int year,DOUBLE value);
  DOUBLE get(int year,int step=-1,int offset=0);
  void print(ostream& out = cout);

};


template<CDVM>
class Abundance_request{
  // 'abundance' covers a whole bunch of related quantities that can be requested.
  //  total numbers of birds, optionally with a selectivity ogive applied,
  //  in specified years and time steps, after a specified proportion of the
  //  mortality in the time step "
private:
  std::string command;
public:
  DOUBLE get_result(Basic_state<DVM>& s, Basic_annual_cycle<DVM>& a, int year, int before_mortality);
  dvector years;
  int step;
  double proportion_mortality;  // observation is after this proportion of the mortality
  std::string selectivity_name; // the name of the ogive in the common block, or "none"
  void print(Basic_state<DVM>& s, ostream& out = cout);
  Abundance_request(Parameter_set<DVM>& p, Basic_state<DVM>& s, const std::string& label);
  Abundance_request(){}
};

template<CDVM>
class Numbers_at_request{
  // 'Numbers' covers a whole bunch of related quantities that can be requested.
  //  numbers of birds in the partition, optionally with a selectivity ogive applied,
  //  in specified years and time steps, after a specified proportion of the
  //  mortality in the time step "

private:
  std::string command;
public:
  VECTOR get_result(Basic_state<DVM>& s, Basic_annual_cycle<DVM>& a, int year, int before_mortality);
  dvector years;
  int step;
  double proportion_mortality;  // observation is after this proportion of the mortality
  std::string selectivity_name; // the name of the ogive in the common block, or "none"
  void print(Basic_state<DVM>& s, ostream& out = cout);
  Numbers_at_request(Parameter_set<DVM>& p, Basic_state<DVM>& s, const std::string& label);
  Numbers_at_request(){}
};

template<CDVM>
class Basic_requests{
  // This class tells the Population_model what results it must put into its Basic_results
  // member, and also what outputs it must print during the run.
  // There are two categories of entries in the Basic_requests:
  // -output switches, like 'actual_catches', which say whether the corresponding result should be recorded,
  // -maps of request objects, like 'catch_at', containing one object per request of that type,
  //  giving its details. The index of the map is the label of the data.
   // See also the set_requests function, which fills in the entries of the requests object.
public:
  int actual_catches,fishing_pressure;
  int lambda;
  int total_survival_at_class;
  std::map<std::string, Abundance_request<DVM> > abundance;
  std::map<std::string, Numbers_at_request<DVM> > numbers_at;
  std::vector<std::string> abundance_labels,numbers_at_labels;
  // includes [selected] numbers 
  
  void print(Basic_state<DVM>& s, ostream& out = cout);
  Basic_requests(Parameter_set<DVM>& p);
  ~Basic_requests();
};

template<CDVM>
class Basic_results{
  // Contains various containers for the results requested in Basic_requests.
  // Plus empty(), which empties / initializes everything.
public:
  std::map<int,std::map<std::string,DOUBLE> > actual_catches,specified_catches, fishing_pressure;
  std::map<int,std::map<int,VECTOR> > total_survival_at_class;  
  int fishing_pressure_limit_exceeded; // Set to 1 if the fishing pressure limit is exceeded during the

  DOUBLE lambda;
  std::map<std::string,std::map<int,DOUBLE> > abundance;
  // abundance[label][yr] is the (numbers or biomass) result of requests.abundance[label] in year yr.
  std::map<std::string,std::map<int,VECTOR> > numbers_at;
  // numbers_at[label][yr] is the (at-size or at-age) result of requests.numbers_at[label] in year yr.
   
  void empty(); 
  void print(Basic_state<DVM>& s, Basic_requests<DVM>& requests,ostream& out = cout);
  Basic_results(Parameter_set<DVM>& p);
  ~Basic_results();
};

int block_search(dvector& blocks,int block);

//############################## END OF POPULATION_SECTION.h ##############################
#endif
