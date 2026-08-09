// const char* time_stamp = "$Date: 2008-09-08 11:17:33 +1200 (Mon, 08 Sep 2008) $\n";
// const char* observations_id = "$Id: observations.h 2229 2008-09-07 23:17:33Z fud $\n";

#if !defined(OBSERVATIONS)
#define OBSERVATIONS

#include "likelihoods.h"


//############################## OBSERVATIONS ##############################
// Forward declarations
template<CDVM> class Observations;
template<CDVM> class Qs;
////////////////////////////////////////////////////////////////////////////
template<CDVM>
class Observations_dataset{
  // This object contains all the observations used in an assessment.
  // The key member is 'obs', a vector of pointers to Observations objects.
  //
  // set_request_parameters() is used to put entries into the Parameter_set which is sent to the
  //   population section, to request the results necessary for calculate_fits() to calculate the fits,
  //   from which get_objective_function() calculates the objective function for each individual
  //   observation and puts the results in objective_components and returns their sum.
  //
  // Use parametric_bootstrap() to randomize all the observations about their fitted values,
  //   according to the specified error distributions (the original observations are not kept).
public:
  std::vector<Observations<DVM>*> obs;
  std::vector<DOUBLE> objective_components;
  void set_request_parameters(Parameter_set<DVM>& p);
  void calculate_fits(Basic_population_section<DVM>& popn);
  DOUBLE get_objective_function();
  void print(ostream& out = cout,int print_fits = 0,int print_resids = 0,
             int print_pearson_resids = 0, int print_normalised_resids = 0);
  void print_objective_components(ostream& out = cout);
  Observations_dataset(Basic_population_section<DVM>& popn,Parameter_set<DVM>& e,int pseudo=0);
  ~Observations_dataset();
};

template<CDVM>
class Observations{
  // The abstract base class for all types of observations.
  // Provides 'label', 'years', pointers to the 'obs' and 'fits' matrices,
  // and 'objective', the latter a pointer to the Objective object, and
  //   -get_objective_function: calculate and return the value of the objective function.
  //   -parametric_bootstrap: causes all the observation values to be randomized about their fitted
  //                          values, according to the specified error distributions (the original
  //                          observations are not kept)
  //   -get_resids, get_pearson_resids, get_normalised_resids:
  //                           return the residuals, Pearson residuals and normalised residuals
  //                           (calculate_fits() should already have been called)
  //                           Normalised residuals are not defined for all error distributions,
  //                           objective->normalised_residuals_defined == 1 if they are or 0 if not,
  //                           in the latter case, the result of get_normalised_resids is undefined.
  //   -fits_resids_defined (this virtual function usually returns 1 (True) but is overridden for e.g. Age_size where it returns 0, meaning that no fits or residuals are valid
  // Classes derived from Observations need to implement the virtual functions
  //   -set_request_parameters: puts entries into the Parameter_set to request the results
  //                            necessary to calculate the fits.
  //   -calculate_fits: obtain the derived quantities E which are used to calculate the fits,
  //              calculate the fits,
  //              as E for proportions or absolute indices,
  //              or qE for relative observations,
  //              or q(E/max(E))^(1/b) for relative observations with curvature and q_type='scaled',
  //              or q(E)^(1/b) for relative observations with curvature and q_type='standard',
  //              as a matrix with one row per year (row & col indices start at 1).
  //              Store them for use in parametric_bootstrap, print_with_fits, get_objective_function.
  //              It is passed (by reference) the population section after the
  //              population section has been successfully run.
  //   -print: prints out a description, and observed values, and optionally fits, residuals, etc.
  //   -and a constructor, which must at least allocate or zero years, obs, fits, and objective.
  // Relative observations classes also need to implement the virtual functions
  //   -relative: is this a relative time series?
  //   -curvature: does this relative time series have curvature? (and if so, what is its type?)
  //   -get_q_name: what is the label of the q used by this relative time_series?
  //   -set_qs_ptr: set a pointer in the Qs object to point to this time series.
  //  (For relative observations, the calculation of nuisance q's occur at a higher level:
  //   so, relative observations classes derived from Time_series need to reach outside and
  //   grab the current value of q each time they are asked to calculate_fits(). Relative
  //   observations with curvature also need to reach outside to get the current value of b.)
public:
  std::string label;
  dvector *years;
  MATRIX *obs;
  MATRIX *fits;
  Objective<DVM>* objective;
  virtual MATRIX get_resids();
  virtual MATRIX get_pearson_resids();
  virtual MATRIX get_normalised_resids();
  virtual int fits_resids_defined(){return 1;}
  virtual DOUBLE get_objective_function();
  virtual void set_request_parameters(Parameter_set<DVM>& p) = 0;
  virtual void calculate_fits(Basic_population_section<DVM>& popn) = 0;
  virtual void print(ostream& out = cout, int print_fits = 0, int print_resids = 0,
                     int print_pearson_resids = 0, int print_normalised_resids = 0) = 0;
  virtual int relative(){return 0;}
  virtual int curvature(){return 0;}
  virtual std::string get_q_name(){return "";}
  virtual void set_qs_ptr(Qs<DVM>* _qs_ptr){fatal("Can't set_qs_ptr except in relative time series");}
  // To extract output for mark_recapture observations only
  virtual dvector get_mark_recapture_banded_no(){fatal("Can't get_mark_recapture_binded_no except in mark_recapture series");return dvector();};
  virtual std::vector<MATRIX> get_mark_recapture_X(){fatal("Can't get_mark_recapture_X except in mark_recapture series");return std::vector<MATRIX>();};
  virtual std::vector<std::vector<VECTOR> > get_mark_recapture_P(){fatal("Can't get_mark_recapture_P except in mark_recapture series"); return std::vector<std::vector<VECTOR> >();};
  virtual std::vector<VECTOR>get_mark_recapture_neg_log_likelihoods(){fatal("Can't get_mark_recapture_neg_log_likelihoods except in mark_recapture series"); return std::vector<VECTOR> ();};
  virtual dvector get_mark_recapture_X_years(){fatal("Can't get_mark_recapture_X_years except in mark_recapture series");return dvector();};
  virtual std::vector<dvector> get_mark_recapture_P_years(){fatal("Can't get_mark_recapture_P_years except in mark_recapture series");return std::vector<dvector>();};
  virtual std::vector<dvector> get_mark_recapture_neg_log_likelihoods_years(){fatal("Can't get_mark_recapture_neg_log_likelihoods_years except in mark_recapture series");return std::vector<dvector>();};

  virtual int is_mark_recapture(){return 0;}

  virtual ~Observations();
};

template<CDVM>
class Abundance : public Observations<DVM> {
  // Observations of absolute biomass or total numbers,
  //  optionally after applying a selectivity ogive.
  // The observations and fits matrices have only 1 column.
  // See also the derived class Relative_abundance.
public:
  void set_request_parameters(Parameter_set<DVM>& p);
  void calculate_fits(Basic_population_section<DVM>& popn);
  void print(ostream& out = cout, int print_fits = 0, int print_resids = 0,
             int print_pearson_resids = 0, int print_normalised_resids = 0);
  Abundance(Basic_population_section<DVM>& popn, Parameter_set<DVM>& e, const std::string& _label,
            int relative, int pseudo);
protected:
  int n_years, obs_per_year;
private:
  int step;                     // time step in which the observations occur
  std::string selectivity_name; // the name of the selectivity ogive in the common block, or "none"
  double proportion_mortality;  // observation is after this proportion of the mortality
};




template<CDVM>
class Relative_abundance : public Abundance<DVM> {
  // Observations of relative biomass or total numbers,
  //  optionally after applying a selectivity ogive.
  // The observations and fits matrices have only 1 column.
  // Inherits set_request_parameters from class Abundance without modification.
  // Contains a pointer to the Qs object so it can extract the current
  //  values of q and b (using qs_ptr->q[q_name], ->b[q_name]). This is filled in
  //  by the Qs constructor.
public:
  void calculate_fits(Basic_population_section<DVM>& popn);
  void print(ostream& out = cout, int print_fits = 0, int print_resids = 0,
             int print_pearson_resids = 0, int print_normalised_resids = 0);
  int relative(){return 1;}
  std::string get_q_name(){return q_name;}
  void set_qs_ptr(Qs<DVM>* _qs_ptr){qs_ptr = _qs_ptr;}
  Relative_abundance(Basic_population_section<DVM>& popn, Parameter_set<DVM>& e, const std::string& _label, int pseudo);
private:
  int has_curvature;
  std::string q_name;
  std::string q_type;
  DOUBLE q, b;
  Qs<DVM>* qs_ptr;
};

template<CDVM>
class Bycatches : public Observations<DVM> {
  // Observations of the incidental catch from a specific fishery,
  // The observations and fits matrices have only 1 column.
public:
  void set_request_parameters(Parameter_set<DVM>& p);
  void calculate_fits(Basic_population_section<DVM>& popn);
  void print(ostream& out = cout, int print_fits = 0, int print_resids = 0,
             int print_pearson_resids = 0, int print_normalised_resids = 0);
  Bycatches(Basic_population_section<DVM>& popn, Parameter_set<DVM>& e, const std::string& _label, int pseudo);
protected:
  int n_years, obs_per_year;
private:
  int step;                     // time step in which the fishery occur
  std::string fishery_name; // the name of the fishery
};

template<CDVM>
class Parameter : public Observations<DVM> {
  // Observations of the derived_paramter,
  // The observations and fits matrices have only 1 column.
  // If "years" is not given, the observed value shall be compared to the parameter value 
  // of the initial year. If observations correspond to a base parameter, the user should
  // define a derived_parameter for it. 
  
public:
	void set_request_parameters(Parameter_set<DVM>& p){};
	void calculate_fits(Basic_population_section<DVM>& popn);
	void print(ostream& out = cout, int print_fits = 0, int print_resids = 0,
             int print_pearson_resids = 0, int print_normalised_resids = 0);
	Parameter(Basic_population_section<DVM>& popn, Parameter_set<DVM>& e, const std::string& _label, int pseudo);
protected:
	int n_years, obs_per_year;
private:
 
	std::string parameter_name;			// the name; of the paramter;
	std::string step;					// the time_step for the derived paramter;	
};

template<CDVM>
class Proportions_at : public Observations<DVM> {
  // Observations of proportions-at-class,
  //  optionally sexed, optionally after applying a selectivity ogive.
  // The columns of the observations and fits matrices are
  //  (if unsexed) there are n_classes[1] columns, one per size/age class
  //  (if sexed)   there are n_classes[1] columns for males then n_classes[2] for females
public:
  void set_request_parameters(Parameter_set<DVM>& p);
  void calculate_fits(Basic_population_section<DVM>& popn);
  void write_to_file(ostream& o, Parameter_set<DVM> &e);
  void print(ostream& out = cout, int print_fits = 0, int print_resids = 0,
             int print_pearson_resids = 0, int print_normalised_resids = 0);
  Proportions_at(Basic_population_section<DVM>& popn, Parameter_set<DVM>& e, const std::string& _label, int pseudo);
private:
  std::string command;
  int n_years, obs_per_year;
  int step;                     // time step in which the observations occur
  int n_classes;            // number of size/age classes observed;
                                //  male then female if sexed, a 1-vector if unsexed
  dvector class_nums;           // class_nums[i] is for the ith bin (for the classes)
                             
                                // The class_nums values are not the actual classes, but refer to the
                                // bin numbers in which the size classes are located. If there is a plus group then
                                // the last bin is class_nums[last entry] inclusive and upwards. 
  int plus_group;               // indicates whether the last class is a plus group
  int sum_to_one;               // 1 = observations and fits sum to 1 for each year,
                                // 0 = observations and fits are proportions of the total
                                // and can sum to less than 1 if not all classes are observed.
  std::string selectivity_name; // the name of the selectivity ogive in the common block, or "none"
  double proportion_mortality;  // observation is after this proportion of the mortality
  void print_header(ostream& out, const std::string& what_it_is); // called repeatedly by print()
};

template<CDVM>
class Mark_recapture : public Observations<DVM> {
  // Observations of mark_recapute data.
  // The start year, end year, and the observed class in each year 
  // is given in one row for each banded bird. The row lengths are 
  // not nessessarily the same for all birds. The observed class 
  // in year y is:
  // - an integer betweeen 1 and n_classes, representing a specific class, 
  // - an integer > n_classes, representing a composite class
  // - 0, if observations were made but the bird was not observed,
  // - -1,if no mark recapute observations were made.
  // A composite class is a user-defined index (> n_classes), referring 
  // to any of the given classes  
  
public:

  DOUBLE get_objective_function(); // must be provided as the 'objective' pointer is null
  int fits_resids_defined(){return 0;} // not defined for this observations type
  MATRIX get_resids(); // overide - do nothing
  MATRIX get_pearson_resids(); // do nothing
  MATRIX get_normalised_resids(); // do nothing
  dvector get_mark_recapture_banded_no();
  std::vector<MATRIX> get_mark_recapture_X();
  std::vector<std::vector<VECTOR> > get_mark_recapture_P();
  std::vector<VECTOR> get_mark_recapture_neg_log_likelihoods();
  dvector get_mark_recapture_X_years();
  std::vector<dvector> get_mark_recapture_P_years();
  std::vector<dvector> get_mark_recapture_neg_log_likelihoods_years();
  int is_mark_recapture(){return 1;}

  void set_request_parameters(Parameter_set<DVM>& p);
  void calculate_fits(Basic_population_section<DVM>& popn);
  void print(ostream& out = cout, int print_fits = 0, int print_resids = 0,
             int print_pearson_resids = 0, int print_normalised_resids = 0);
  Mark_recapture(Basic_population_section<DVM>& popn, Parameter_set<DVM>& e, const std::string& _label);
 
  //obs_classes[b][y] is the observed class for ith banded bird in year y
  dvector banded_no;
  dvector composite_class_indices;
  std::map<int,dvector> composite_classes; 
  std::map<int,dvector> all_classes;  //composite_classes, non_composite_classes,0 and 1;

  int n_banded;
  std::map<double,dvector> obs_classes;
  std::map<double,double> obs_first_years;
  std::map<double,double> obs_last_years;

  int optimiser	;						//optimiser is switched on if mark_recapture_optimiser[label] command exists
										//each sub-command assign to each binded bird a 'similar' bird, which has the same
										//obs_first_year and identical obs_classes up to the year stored in similar_binded_year;
										//mark_recapture_optimiser[label] command block is automatedly generated by an external
										//R script 
  std::map<double,double> similar_binded_no;	
  std::map<double,double> similar_binded_year;

  double obs_first_year,obs_last_year;
  std::string	resight_p_name;
  // X[y][i][j] is the probability that a bird in class i in year y will be alive and in class j
  // in the following year. This is calculated by multiplying the overall survivals for each time step
  // between the observations together with the transition probability.  
  // obs_first_year <= y <=obs_last_year-1
  std::map<int, MATRIX> X;
  // P[b][y][i] is the probability, given the observations on the bth bird up to and including year y, 
  // that the bth banded bird is in non-composte class i in the year.
  // obs_first_year <= y <=obs_last_year-1
  std::map<int, std::map<int,VECTOR> > P;
  int step;                     // time step in which the observations occur
  double proportion_mortality;  // observation is after this proportion of the mortality
  std::string command;
  std::map<int,VECTOR> neg_log_likelihoods; //neg_log_likelihoods[b][y] is the neg_log_likelihoods for the bth bird observed in year y;
};

//template<CDVM>
//DOUBLE multi_T_by_step(std::map<int,std::map<int,VECTOR>>& T,int y,int class,int start_step,int end_step);
//############################## END OF OBSERVATIONS.h ##############################
#endif
