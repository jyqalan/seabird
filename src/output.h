// const char* time_stamp = "$Date: 2008-04-16 12:30:25 +1200 (Wed, 16 Apr 2008) $\n";
// const char* output_id = "$Id: output.h 1880 2008-04-16 00:30:25Z fud $\n";

#if !defined(OUTPUT)
#define OUTPUT
#include "parameter_set.h"

//############################## REQUESTS FOR PRINTING ##############################
template<CDVM> class Observations_dataset;
template<CDVM> class Estimation_section;

/////////////////////////////////////////////////////////////////////////////////////
class Print_requests{
  // Lists the things which the estimation section is to print out as it runs,
  //  including the things which the population section should print out when it is
  //   called by the estimation section.
public:
  // Estimation section stuff:
  int parameters; // the population, estimation, and output parameters as they are read in from files
  int unused_parameters; // names of the parameters which are read in and never accessed
  int estimation_section; // a description of the estimation section
  int fits;       // after a model run or a point estimate, print the fits
  int fits_every_eval; // every time the objective function is calculated, print the fits
  int resids;     // when printing the fits, print the residuals as well
  int pearson_resids; // when printing the fits, print the Pearson residuals as well
  int normalised_resids; // when printing the fits, print the normalised residuals as well
  int objective_every_eval; // every time the objective function is calculated, print the objective
  // function and its components
  int parameters_every_eval; // every time the objective function is calculated, print the free                           // parameter values, in a verbose format
  int parameter_vector_every_eval; // every time the objective function is calculated, print
                                   // the free parameter values, in the standard parameter file format
                                   // (good for restarting an estimation run when it crashes;
                                   // just copy it out into a text file and restart with -i)
  int covariance; // after an -e or -E run, print the approximate covariance (inverse of the
                  // Hessian approximation) and correlation matrices.
  int eigenvalues; // after an -e or -E run, print out the eigenvalues of the Hessian matrix
 
  // Population section stuff:
  int population_section; // a description of the population section
  int requests;     // the requests for outputs passed to the population section
  int results;      // the corresponding outputs
  int initial_state; // the state after initialization
  int state_annually; // the state after every year
  int state_every_step; // the state after every time step
  int final_state; // the state at the end of the run

  Print_requests(Parameter_set<double,dvector,dmatrix>& o, int suppress_population_printing = 0);
};

//############################## OUTPUT QUANTITIES ##############################
class Quantity_requests{
  // Lists the output quantities which should be extracted once the Estimation_section
  //  has done its thing.
  // (This does not include the objective function and the fits and residuals,
  //   which are the responsibility of the Estimation_section to collect.
  //  Generally it doesn't include things which the Estimation_ and Population_sections should
  //   print out as they go - see class Print_requests above.)
  // The set_request_parameters() function is used to tell the Population_section
  //  about all the quantities it should produce.
public:
  int projection; // are these quantities to be projected into the future?
  std::vector<std::string> scalar_parameters; // the names of the parameters to be extracted
  std::vector<std::string> vector_parameters;
  std::vector<std::string> base_parameters;
  std::vector<std::string> base_parameters_labels;
  std::vector<dvector> base_parameters_year_blocks;  
  std::vector<std::string> derived_parameters;
  std::vector<vector<int> > derived_parameters_years;
  int nuisance_qs; // should nuisance q's be extracted?

  int lambda; // should lambda be extracted?
  std::vector<int> initialisation_parameters; // the years initialisation_parameters be extracted
  std::vector<int> initialisation_at_class; // the years initialisation_at_class be extracted?
  std::vector<int> recruitment_at_class;				// the years for which recruitment_at_class should be extracted;
  std::vector<int> survival_at_class;					// the years for which survival_at_class should be extracted;
  std::vector<int> survival_parameters;					// the years for which mapped survival parameters should be extracted;
  std::vector<int> total_survival_at_class;				// the years for which total survival_at_class (including fishing mortality) should be extracted;
  std::vector<int> transition_at_class;					// the years for which transition_at_class should be extracted;
  std::vector<int> transition_parameters;				// the years for which mapped transition parameters should be extracted;
  std::vector<std::vector<int> > resight_p_at_class;					// the years for which resight_p_at_class should be extracted;
  std::vector<std::vector<int> > resight_p_parameters;				// the years for which mapped resight_p parameters should be extracted;
  std::vector<std::vector<int> > selectivity_at_class;				// the years for which selectivity_at_class should be extracted;
  std::vector<std::vector<int> > selectivity_parameters;				// the years for which mapped selectivity parameters should be extracted;
  std::vector<int> actual_catches; // the years for which actual bycatches should be extracted
  std::vector<int> fishing_pressures; // the years for which fishing pressures should be extracted

  int fits, resids, pearson_resids, normalised_resids; // should fits, residuals, pearson residuals and normalised residuals be extracted for each applicable set of observations?
  int mark_recapture_X,mark_recapture_P,mark_recapture_neg_log_likelihoods;
  Observations_dataset<double,dvector,dmatrix> *pseudo_observations;
  // a pointer to the observations_dataset that will be used to generate the pseudo-fits
  Observations_dataset<double,dvector,dmatrix> *original_observations;
  // a pointer to the original observations_dataset so we can switch back to it

  int initial, current, final,time_steps;

  // the 'initial', 'current', and 'final' years and the recruitment delay 'y_enter'
  //  as extracted from the Population_section
  void set_request_parameters(Parameter_set<double,dvector,dmatrix>& p);
  Quantity_requests(Parameter_set<double,dvector,dmatrix>& o, Estimation_section<double,dvector,dmatrix>& estimation_section, int _projection = 0);
  ~Quantity_requests();
};

class Quantity_results{
  // The key function of the Quantity_results object is get(), which takes
  //  -a Quantity_requests
  //  -an Estimation_section (must be non-differentiable)
  //  -a vector of parameter values
  // and uses the Estimation_section to generate the outputs requested in the Quantity_requests object.
  // These outputs are stored within the Quantity_results, which can be printed.
  // empty() clears the results object.
  // In MCMC, there will be many sets of quantities generated, which we output as a large matrix,
  //  with one row per point in the posterior sample. To do this, we use make_header(), which
  //  generates the header row of the matrix, and make_vector(), which packs all the elements
  //  of the Quantity_results into a vector. Make sure to call get() at least once before make_header()
  //  and make_header() before make_vector().
public:
  void get(Quantity_requests& requests,
           Estimation_section<double,dvector,dmatrix>& estimation);
  std::vector<double> scalar_parameters;
  std::vector<dvector> vector_parameters;
  std::vector<dvector> base_parameters;
  std::vector<dvector> derived_parameters;
  std::vector<double> nuisance_qs;
  std::vector<std::string> nuisance_qs_names;  
  double lambda;
  std::vector<dvector> initialisation_parameters;	// there should only be one dvector
  std::vector<dvector> initialisation_at_class;		// there should only be one dvector
  std::vector<dvector> actual_catches,fishing_pressures;
  std::vector<std::string> recruitment_classes; 
  std::vector<dvector> recruitment_at_class;
  std::vector<std::vector<dvector> > survival_at_class;      //  survial at class for each time step
  std::vector<dvector> survival_parameters;
  std::vector<std::vector<dvector> > total_survival_at_class;
  std::vector<dmatrix>	transition_at_class;
  std::vector<dvector>  transition_parameters;
  std::vector< std::vector<dvector> >  resight_p_at_class;
  std::vector< std::vector<dvector> >  resight_p_parameters;
  std::vector< std::vector<dvector> >  selectivity_at_class;
  std::vector< std::vector<dvector> >  selectivity_parameters;

  std::vector<std::string> resight_p_names; 
  std::vector<std::string> selectivity_names; 

  std::vector<dmatrix> fits;
  std::vector<dmatrix> resids;
  std::vector<dmatrix> pearson_resids;
  std::vector<dmatrix> normalised_resids;
  std::vector<int> fits_exist;
  std::vector<int> normalised_resids_exist;
  std::vector<std::string> fits_resids_labels;
  std::vector<dvector> fits_resids_years;
  std::vector<dmatrix> pseudofits;
  std::vector<std::string> pseudofits_labels;
  std::vector<dvector> pseudofits_years;
   
  std::vector<std::vector<dmatrix> > mark_recapture_X;
  std::vector<std::vector<std::vector<dvector> > > mark_recapture_P;
  std::vector<std::vector<dvector> >mark_recapture_neg_log_likelihoods;

  std::vector<dvector> mark_recapture_banded_no;
  std::vector<dvector> mark_recapture_X_years;
  std::vector<std::vector<dvector> > mark_recapture_P_years;
  std::vector<std::vector<dvector> > mark_recapture_neg_log_likelihoods_years;

  std::vector<std::string> mark_recapture_labels;

  std::vector<std::string> fishery_names;
  int n_fisheries;
  void empty();
  std::string make_header(Quantity_requests& quantity_requests);
  int n_quantities;
  dvector make_vector(Quantity_requests& quantity_requests);

  void print(Quantity_requests& quantity_requests, ostream& out = cout);
  Quantity_results();
};
//############################## END OF OUTPUT.h ##############################
#endif
