// const char* time_stamp = "$Date: 2008-03-11 12:46:10 +1300 (Tue, 11 Mar 2008) $\n";
// const char* estimation_section_id = "$Id: estimation_section.h 1876 2008-03-10 23:46:10Z fud $\n";

#if !defined(ESTIMATION_SECTION)
#define ESTIMATION_SECTION

//############################## ESTIMATION SECTION ##############################
#include "population_section.h"
#include "priors.h"
#include "observations.h"
#include "penalties.h"
#include "output.h"

// Forward declarations
template<CDVM> class Free_parameters;
template<CDVM> class Qs;
template<CDVM> class MCMC_settings;

template<CDVM>
class Estimation_section{
public:
  std::string estimator;     
  int do_MCMC, do_covariance;
  double grad_tol;
  long int RNG_seed;       
  Basic_population_section<DVM>* population_section;
  Free_parameters<DVM>* free_parameters;
  std::vector<DOUBLE> components;
  std::vector<std::string> component_names;
  dmatrix *covariance;  
  Observations_dataset<DVM>* observations_dataset;
  Qs<DVM>* qs;
  Penalties<DVM>* penalties;
  Print_requests* print_requests;
  MCMC_settings<DVM>* mcmc_settings;
  Parameter_set<DVM> p;
  Parameter_set<DVM> e;
  DOUBLE get_objective_function();
  void profile(string parameters_output_file = "", const VECTOR& minimum = VECTOR("{-1}")); 
  double point_estimate(int& status, int multiphase = 1, int finite_differences = 0);
  void run_MCMC(const dvector& posterior_mode, const dmatrix& _covariance,
                ostream& samples_out, ostream& objectives_out, const dvector& _start = dvector("{-1}"),
                int starting_sample = 0, double starting_stepsize = 0, int starting_successful_jumps = 0);
  void tweak_covariance_matrix(dmatrix& covariance); // used by run_MCMC

  void insert_free_parameters();
  int phases;
  void print_objective_components(ostream& out = cout);  
  void print(ostream& out = cout);
  Estimation_section(const std::string& population_file, const std::string& estimation_file,Print_requests *_print_requests,
                     int _do_MCMC, int _do_covariance, long int _RNG_seed = 0);
  ~Estimation_section();
};


//############################## PARAMETERS ##############################
template<CDVM>
class Free_parameters{
public:
  int n_scalars;
  std::vector<std::string> scalar_parameter_names;
  std::vector<Scalar_prior<DVM>*> scalar_priors;
  std::vector<std::vector<std::string> > scalar_same;
  std::vector<int> scalar_phases;
  std::vector<int> scalar_MCMC_fixed;
  int n_vectors;
  std::vector<std::string> vector_parameter_names;
  std::vector<int> vector_parameter_sizes;
  std::vector<int> vector_parameter_is_base_parameter;
  std::vector<std::string> vector_parameter_labels; // labels for base_parameter, "-1" otherwise
  std::vector<std::vector<std::string> > vector_same;
  std::vector<std::vector<std::string> > vector_same_labels;
  std::vector<Vector_prior<DVM>*> vector_priors;
  std::vector<int> vector_phases;
  std::vector<int> vector_MCMC_fixed;
  
  Free_parameters(Parameter_set<DVM>& e, Parameter_set<DVM>& p);
  ~Free_parameters();
  VECTOR get();
  DOUBLE get_scalar(int i);
  VECTOR get_vector(int i);
  void set(const VECTOR& v); 
  dvector get_lower_bounds();
  dvector get_upper_bounds();
  int within_bounds(const VECTOR& v);
  void fix_scalar(int par_no);
  void fix_vector(int par_no);
  void fix_vector(int par_no, int element_no);  
  void free_scalar(int par_no);
  void free_vector(int par_no);
  std::vector<DOUBLE> prior_components;
  DOUBLE get_prior();
    
  void check_file_header(const std::string& header);
  int get_input_file_by_line(ifstream* input_file, std::string parameters_input_file, dvector& parameter_values);
  std::string make_file_header();
  void print_bounds_check(ostream& out = cout);
  void print(int priors = 1, ostream& out = cout);

private:
  VECTOR *values;
  std::vector<double> scalar_original_lower_bounds;
  std::vector<double> scalar_original_upper_bounds;
  std::vector<dvector> vector_original_lower_bounds;
  std::vector<dvector> vector_original_upper_bounds;
  
};


//############################## Q'S ##############################
template<CDVM>
class Qs{
  // Contains q and b parameters used in calculating the fits to relative observations.
  // The values of q and b can be inserted into the Qs object by some higher level function,
  //  and the Observations objects can then extract them (by name).
  // The Qs object also has the get_nuisance_qs function which calls calculate_fits() for each
  //  relative Observations, uses the results to calculate nuisance q's, fills them in
  //  in the Qs.q object, and in a Bayesian analysis, fills in q_prior_components.
  // Construct the Qs object from an Observations_dataset object, which tells it
  //  what q's there are, and fills in pointers to the Qs in all Observations observations
  //  and vice versa: then from the estimation parameters it extracts q's if method="free"
  //  (these starting values are not needed for "nuisance"),
  //  and bounds, and priors in a Bayesian analysis, on q, if method is not "free"
  //  (if "free" then the bounds and priors are kept with those of the rest of the free parameters),
  //  and curvature parameters b, if given.
public:
  int curvature;                   // does any relative time series have curvature?
  std::string q_type;              // if curvature, what is the q_type ('standard' or 'scaled')
  std::vector<std::string> q_names;// all the q's
  std::map<std::string,string> method; //ontains the method of q, by name
  std::map<std::string,DOUBLE> q;  // contains the current values of q, by name
  std::map<std::string,DOUBLE> b;  // contains the current values of b, by name
                                   //  (all 1 if !curvature)
  void get_nuisance_qs(Basic_population_section<DVM>& popn);
  std::map<std::string, Scalar_prior<DVM>*> q_priors;
  int bayesian;
  std::map<std::string,DOUBLE> q_prior_components;
  int any_relative_indices();
  std::map<std::string, std::vector<Observations<DVM>*> > ts_ptrs;
  // ts_ptrs[name] is a vector of pointers to the Observations sharing the q called 'name'.
  // Used by get_nuisance_qs()
  std::map<std::string, std::string> ts_objectives;
  // ts_objectives[name] says what kind of objective function is being used by the
  //  Observations sharing the q called 'name'.
  // They should all have the same objective function (this is checked by Qs::Qs).
  void print_bounds_check(ostream& out = cout, const std::string q_method="method");
  void print(ostream& out = cout);
  Qs(Observations_dataset<DVM>& o,
     Parameter_set<DVM>& e);
  ~Qs();
};

//############################## Minimiser interface ##############################
template<CDVM>
class Minimiser_interface{
  // Used as an interface between the Estimation_section and the Betadiff function 'optimise'.
public:
  DOUBLE operator()(Estimation_section<double,dvector,dmatrix>& est,
                    const dvector& par_values){
    DEBUG2("Minimiser_interface::operator()");
    est.free_parameters->set(par_values);
    return est.get_objective_function();
  }
  DOUBLE operator()(Estimation_section<dvariable,dvv,dvm>& est,
                    const dvv& par_values){
    DEBUG2("Minimiser_interface::operator()");
    est.free_parameters->set(par_values);
    return est.get_objective_function();
  }
  DOUBLE operator()(Estimation_section<double,dvector,dmatrix>& est,
                    const dvv& par_values){
    // this should never happen, we put it in to make the code compile
    fatal("weird error");
  return 0;
  }
  DOUBLE operator()(Estimation_section<dvariable,dvv,dvm>& est,
                    const dvector& par_values){
    // this should never happen, we put it in to make the code compile
    fatal("weird error");
  return 0;
  }
};

template<CDVM>
class MCMC_settings{
  // Holds parameters relating to the MCMC process.
public:
  double start; // If 0, start at the posterior mode. If >0, this is the factor by which the
                // covariance matrix at the posterior mode should
                // be multiplied when drawing a random starting point.
                // In either case, the user can override by providing
                // an input file containing the starting point.
  int length;  // the length of the chain, unless you interrupt it first
  int keep;    // record only samples of numbers n such that n is evenly divisible by keep
  int proposal_t; // should the multivariate t be used as the proposal distribution (rather than MVN)?
  int df; // if so, how many df should be used?
  double max_cor; // maximum absolute correlation in the covariance matrix of the proposal distn
  std::string covariance_adjustment_method;  //method for adjustment of small variance/correlations of covariance matrix
  double min_diff; // minimum diff of the covariance matrix of the proposal distn (either a min sd. or min correlation
  double stepsize;   // the initial stepsize. If 0, the default of 2.4/sqrt(n. free params) is used.
  int adaptive_stepsize; // should the MCMC stepsize be altered during the run?
  dvector *adapt_at; // if so, at what iterations?
  int adaptive_covariance; // should the MCMC covariance matrix be altered during the run?
  dvector *adapt_covariance_at; // if so, at what iterations?
  double adaptive_covariance_stepsize;   // The new stepsize used whenever the covariance matrix is altered.
  int adaptive_covariance_discard; // the initial portion of the chain discarded before estimating the covariance matrix, when adaptive covariance is used
  int adaptive_covariance_transitions; // the chain must move at least this many times in the portion of the chain used for estimating the covariance matrix, when adaptive covariance is used
  std::vector<std::string> machine_names; // these are inserted into the names of MCMC results
                                          // files; they are only used by the code when trying
                                          // to find all the results files for a given run.
  int burn_in; // the length of the burn-in period
  int subsample_size; // how big a subsample should be collected from the results files?
  int systematic; // should the posterior subsampling be systematic?
  int prior_reweighting; // should the posterior subsample be generated using prior reweighting?
  void print(ostream& out = cout);
  MCMC_settings(Parameter_set<DVM>& e);
};
//############################## END OF ESTIMATION_SECTION.h ##############################
#endif

