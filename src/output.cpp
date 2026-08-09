// const char* time_stamp = "$Date: 2008-05-20 17:02:05 +1200 (Tue, 20 May 2008) $\n";
// const char* output_cpp_id = "$Id: output.cpp 1894 2008-05-20 05:02:05Z fud $\n";

//############################## REQUESTS FOR PRINTING ##############################

#include "development.h"
#include "estimation_section.h"
#include "observations.h"
#include "output.h"

///////////////////////////////////////////////////////////////////////////////////////
Print_requests::Print_requests(Parameter_set<double,dvector,dmatrix>& o,
                               int suppress_population_printing){
  DEBUG2("Print_requests::Print_requests");

  parameters = o.get_bool("print.parameters",0);
  unused_parameters = o.get_bool("print.unused_parameters",0);
  estimation_section = o.get_bool("print.estimation_section",0);
  fits = o.get_bool("print.fits",0);
  fits_every_eval = o.get_bool("print.fits_every_eval",0);
  resids = o.get_bool("print.resids",0);
  pearson_resids = o.get_bool("print.pearson_resids",0);
  normalised_resids = o.get_bool("print.normalised_resids",0);
  objective_every_eval = o.get_bool("print.objective_every_eval",0);  
  parameters_every_eval = o.get_bool("print.parameters_every_eval",0);
  parameter_vector_every_eval = o.get_bool("print.parameter_vector_every_eval",0);
  covariance = o.get_bool("print.covariance",0);
  
  eigenvalues = o.get_bool("print.eigenvalues",0);

  if (!suppress_population_printing){
    requests = o.get_bool("print.requests",0);
    results = o.get_bool("print.results",0);
    population_section = o.get_bool("print.population_section",0);
    initial_state = o.get_bool("print.initial_state",0);
    state_annually = o.get_bool("print.state_annually",0);
    state_every_step = o.get_bool("print.state_every_step",0);
    final_state = o.get_bool("print.final_state",0);
  } else {
    requests = 0;
    results = 0;
    population_section = 0;
    initial_state = 0;
    state_annually = 0;
    state_every_step = 0;
    final_state = 0;
  }
}

//############################## OUTPUT QUANTITIES ##############################
void Quantity_requests::set_request_parameters(Parameter_set<double,dvector,dmatrix>& p){
  // Add any necessary requests for results to the population Parameter_set.
  // Called by Quantity_results::get().
  DEBUG1("Quantity_requests::set_request_parameters");
  if (actual_catches.size() > 0)  p.put_int("requests.actual_catches",1);
  if (fishing_pressures.size() > 0) p.put_int("requests.fishing_pressure",1);
  if (lambda) p.put_int("requests.lambda",1);
  if (initialisation_at_class.size() > 0) p.put_int("requests.initialisation_at_class",1);
  if (initialisation_parameters.size() >0 ) p.put_int("requests.initialisation_parameters",1);
  if (recruitment_at_class.size() > 0) p.put_int("requests.recruitment_at_class",1);
  if (survival_at_class.size() > 0) p.put_int("requests.survival_at_class",1);
  if (survival_parameters.size() > 0) p.put_int("requests.survival_parameters",1);
  if (total_survival_at_class.size() > 0) p.put_int("requests.total_survival_at_class",1);
  if (transition_at_class.size() > 0) p.put_int("requests.transition_at_class",1);
  if (transition_parameters.size() > 0) p.put_int("requests.transition_parameters",1);

}

Quantity_requests::Quantity_requests(Parameter_set<double,dvector,dmatrix>& o,Estimation_section<double,dvector,dmatrix>& estimation_section, int _projection)   
{
                                                                             // Construct the Quantity_requests from the output parameter set,
  //  drawing information about model structure from the estimation_section as necessary.
	DEBUG1("Quantity_requests::Quantity_requests");
	initial = estimation_section.population_section->annual_cycle->initial;
	current = estimation_section.population_section->annual_cycle->current;
	final = estimation_section.population_section->annual_cycle->final;
	time_steps = estimation_section.population_section->annual_cycle->time_steps;
	projection = _projection;
    
  if (o.get_bool("quantities.all_free_parameters",0)){
     for (int i=0; i<estimation_section.free_parameters->n_scalars; i++){
         scalar_parameters.push_back(estimation_section.free_parameters->scalar_parameter_names[i]);
     }
     for (int i=0; i<estimation_section.free_parameters->n_vectors; i++){
         if(estimation_section.free_parameters->vector_parameter_is_base_parameter[i]){
             base_parameters.push_back(estimation_section.free_parameters->vector_parameter_names[i]);
             base_parameters_labels.push_back(estimation_section.free_parameters->vector_parameter_labels[i]);
			 if (_projection) {
				base_parameters_year_blocks.push_back(*(estimation_section.population_section->state.base_parameters[base_parameters[i]]->year_blocks));
			 } else {
				base_parameters_year_blocks.push_back(*(estimation_section.population_section->state.base_parameters[base_parameters[i]]->model_year_blocks));
			 }	
         }else{
             vector_parameters.push_back(estimation_section.free_parameters->vector_parameter_names[i]);
         }
     }
  }
  std::vector<std::string> scalars;
  scalars.push_back("int");
  scalars.push_back("constant");
  scalars.push_back("estimable");
  if (o.present("quantities.scalar_parameters")){
    std::vector<std::string> parameter_names = o.get_vector_of_strings("quantities.scalar_parameters");
    for (int i=0; i<parameter_names.size(); i++){
      check_parname(parameter_names[i],estimation_section.p,estimation_section.e,"list of scalar parameters in quantities block",scalars);
      if (!in(scalar_parameters,parameter_names[i])){
        scalar_parameters.push_back(parameter_names[i]);}
    }
  }
  std::vector<std::string> vectors;
  vectors.push_back("constant_vector");
  vectors.push_back("estimable_vector");
  if (o.present("quantities.vector_parameters")){
    std::vector<std::string> parameter_names = o.get_vector_of_strings("quantities.vector_parameters");
    for (int i=0; i<parameter_names.size(); i++){
      if (!in(vector_parameters,parameter_names[i])){
                check_parname(parameter_names[i],estimation_section.p,estimation_section.e,"list of vector parameters in quantities block",vectors);
        vector_parameters.push_back(parameter_names[i]);}
    }
  }

  if (o.present("quantities.base_parameters")){
    std::vector<std::string> parameter_names = o.get_vector_of_strings("quantities.base_parameters");
    for (int i=0; i<parameter_names.size(); i++){
      if (!in(base_parameters,parameter_names[i])){
         string label;
         std::string partype=check_userparname(parameter_names[i],estimation_section.p,"quantities.base_parameters ",label);
         if(partype=="estimable_vector"){
             base_parameters.push_back(estimation_section.p.get_string("base_parameter["+label+"].name"));
             base_parameters_labels.push_back(label);
			 if (_projection) {
				base_parameters_year_blocks.push_back(*(estimation_section.population_section->state.base_parameters[base_parameters[i]]->year_blocks));
			 } else {
				base_parameters_year_blocks.push_back(*(estimation_section.population_section->state.base_parameters[base_parameters[i]]->model_year_blocks));
			 }	
         }else{
             fatal("quantities.base_parameters\n You ask for "+parameter_names[i]+",this is not a user defined base parameter");
         }
      }
    }
  }
  
	if (o.present("quantities.derived_parameters")){
		std::vector<std::string> parameter_names = o.get_vector_of_strings("quantities.derived_parameters");
		vector<int> years; //  years for a range of output quantities
		for (int year=initial; year<=current; year++){
			years.push_back(year);}
		if (projection){
			for (int year=(current+1); year<=final; year++){
				years.push_back(year);}
		}
		vector<int> initial_year;
        initial_year.push_back(initial);
		for (int i=0; i<parameter_names.size(); i++){
			if (!in(derived_parameters,parameter_names[i])){
				Derived_parameter<double,dvector,dmatrix>* dp=0;
				dp=estimation_section.population_section->state.derived_parameters[parameter_names[i]];
				if(dp!=0){
					derived_parameters.push_back(parameter_names[i]);
					if(dp->time_varying){
						derived_parameters_years.push_back(years);
					} else {
						derived_parameters_years.push_back(initial_year);
					}
				} else {
					fatal("quantities.derived_parameters\n You ask for "+parameter_names[i]+",this is not a derived parameter");
				}
			}
		}
	}
	nuisance_qs = o.get_bool("quantities.nuisance_qs",0);  
	lambda=o.get_bool("quantities.lambda",0);

	if (o.get_bool("quantities.initialisation_parameters",0) || o.get_bool("quantities.initialisation_at_class",0)){
		if (estimation_section.population_section->annual_cycle->initialisation->initial_run!=0){
			fatal("You asked for quantities.initialisation_parameters or quantities.initialisation_at_class, but the partition is initialised with the proportional equilibrium method! ");
		}
		if(o.get_bool("quantities.initialisation_parameters",0)) {
			initialisation_parameters.push_back(estimation_section.population_section->annual_cycle->initial-1);
		}
		if(o.get_bool("quantities.initialisation_at_class",0)) {
			initialisation_at_class.push_back(estimation_section.population_section->annual_cycle->initial-1);
		}

	}

	if (lambda){
		if (estimation_section.population_section->annual_cycle->initialisation->initial_run==0){
			fatal("You asked for quantities.lambda, but the partition is not initialised with the proportional equilibrium method! ");
		}
	}

	if (o.get_bool("quantities.actual_catches",0)){
		if (estimation_section.population_section->annual_cycle->n_fisheries==0){
			fatal("You asked for quantities.actual_catches, but no fishery defined in the poulation file");
		}
		for (int year=initial; year<=current; year++){
			actual_catches.push_back(year);}
		if (projection){
			for (int year=(current+1); year<=final; year++){
				actual_catches.push_back(year);}
		}
	}
	if (o.get_bool("quantities.fishing_pressures",0)){
		if (estimation_section.population_section->annual_cycle->n_fisheries==0){
			fatal("You asked for quantities.fishing_pressures, but no fishery defined in the poulation file");
		}
		for (int year=initial; year<=current; year++){
			fishing_pressures.push_back(year);}
		if (projection){
			for (int year=(current+1); year<=final; year++){
				fishing_pressures.push_back(year);}
		}
	}

    if (o.get_bool("quantities.recruitment_at_class",0)){
		if(estimation_section.population_section->annual_cycle->recruitment->is_recruitment_time_varying(estimation_section.population_section->state)){
			for (int year=initial; year<=current; year++){
				recruitment_at_class.push_back(year);}
			if (projection){
				for (int year=(current+1); year<=final; year++){
					recruitment_at_class.push_back(year);}
			}
		} else {
			recruitment_at_class.push_back(initial);
		}
	}
	if (o.get_bool("quantities.survival_at_class",0)){
		int time_varying= 0;
		for (int i=1;i<=estimation_section.population_section->annual_cycle->time_steps;i++){
			if(estimation_section.population_section->annual_cycle->mortality[i]->is_survival_time_varying(estimation_section.population_section->state)){
				time_varying=1;
				break;
			}
		}
		if (time_varying){
			for (int year=initial; year<=current; year++){
				survival_at_class.push_back(year);}
			if (projection){
				for (int year=(current+1); year<=final; year++){
					survival_at_class.push_back(year);}
			}
		} else {
			survival_at_class.push_back(initial);
		}
	}

	if (o.get_bool("quantities.survival_parameters",0)){
		int time_varying= 0;
		for (int i=1;i<=estimation_section.population_section->annual_cycle->time_steps;i++){
			if(estimation_section.population_section->annual_cycle->mortality[i]->is_survival_time_varying(estimation_section.population_section->state)){
				time_varying=1;
				break;
			}
		}
		if (time_varying){
			for (int year=initial; year<=current; year++){
				survival_parameters.push_back(year);}
			if (projection){
				for (int year=(current+1); year<=final; year++){
					survival_parameters.push_back(year);}
			}
		} else {
			survival_parameters.push_back(initial);
		}
	}

	if (o.get_bool("quantities.total_survival_at_class",0)){
		for (int year=initial; year<=current; year++){
			total_survival_at_class.push_back(year);
		}
		if (projection){
			for (int year=(current+1); year<=final; year++){
				total_survival_at_class.push_back(year);
			}
		}  
	}

	if (o.get_bool("quantities.transition_at_class",0)){
		if(estimation_section.population_section->annual_cycle->transition->is_transition_time_varying(estimation_section.population_section->state)){
			for (int year=initial; year<=current; year++){
				transition_at_class.push_back(year);}
			if (projection){
				for (int year=(current+1); year<=final; year++){
					transition_at_class.push_back(year);}
			}
		} else {
			transition_at_class.push_back(initial);
		}
	}

	if (o.get_bool("quantities.transition_parameters",0)){
		if(estimation_section.population_section->annual_cycle->transition->is_transition_time_varying(estimation_section.population_section->state)){
			for (int year=initial; year<=current; year++){
				transition_parameters.push_back(year);}
			if (projection){
				for (int year=(current+1); year<=final; year++){
					transition_parameters.push_back(year);}
			}
		} else {
			transition_parameters.push_back(initial);
		}
	}

	if (o.get_bool("quantities.resight_p_at_class",0)){
		if(estimation_section.population_section->annual_cycle->resight_p_names.size()==0){
			fatal("You ask for quantities.resight_p_at_class, but no resight_p is defined!");}
		vector<int> years; //  years for a range of output quantities
		for (int year=initial; year<=current; year++){
			years.push_back(year);
		}  // I suppose no resight_p_at_class of mark_recapture time series will be calculated in projection
		vector<int> initial_year;
        initial_year.push_back(initial);
		for (int i=1; i<estimation_section.population_section->annual_cycle->resight_p_names.size();i++){
			std::string resight_p_name = estimation_section.population_section->annual_cycle->resight_p_names[i];
			if(estimation_section.population_section->annual_cycle->resight_ps[resight_p_name]->is_resight_p_time_varying(estimation_section.population_section->state)){
				resight_p_at_class.push_back(years);
			} else {
				resight_p_at_class.push_back(initial_year);
			}
		}
	}
	if (o.get_bool("quantities.resight_p_parameters",0)){
		if(estimation_section.population_section->annual_cycle->resight_p_names.size()==0){
			fatal("You ask for quantities.resight_p_parameters, but no resight_p is defined!");
		}
		vector<int> years; //  years for a range of output quantities
		for (int year=initial; year<=current; year++){
			years.push_back(year);
		}  // I suppose no resight_p_at_class of mark_recapture time series will be calculated in projection
		vector<int> initial_year;
        initial_year.push_back(initial);
		for (int i=1; i<estimation_section.population_section->annual_cycle->resight_p_names.size();i++){
			std::string resight_p_name = estimation_section.population_section->annual_cycle->resight_p_names[i];
			if(estimation_section.population_section->annual_cycle->resight_ps[resight_p_name]->is_resight_p_time_varying(estimation_section.population_section->state)){
				resight_p_parameters.push_back(years);
			} else {
				resight_p_parameters.push_back(initial_year);
			}
		}
	}

	if (o.get_bool("quantities.selectivity_at_class",0)){
		if(estimation_section.population_section->annual_cycle->selectivity_names.size()==0){
			fatal("You ask for quantities.selectivity_at_class, but no selectivity is defined!");}
		vector<int> years; //  years for a range of output quantities
		for (int year=initial; year<=current; year++){
			years.push_back(year);
		}  
		if (projection){
			for (int year=(current+1); year<=final; year++){
				years.push_back(year);}
		}
		vector<int> initial_year;
        initial_year.push_back(initial);
		for (int i=1; i<estimation_section.population_section->annual_cycle->selectivity_names.size();i++){
			std::string selectivity_name = estimation_section.population_section->annual_cycle->selectivity_names[i];
			if(estimation_section.population_section->annual_cycle->selectivities[selectivity_name]->is_selectivity_time_varying(estimation_section.population_section->state)){
				selectivity_at_class.push_back(years);
			} else {
				selectivity_at_class.push_back(initial_year);
			}
		}

	}

	if (o.get_bool("quantities.selectivity_parameters",0)){
		if(estimation_section.population_section->annual_cycle->selectivity_names.size()==0){
			fatal("You ask for quantities.selectivity_parameters, but no selectivity is defined!");}
		vector<int> years; //  years for a range of output quantities
		for (int year=initial; year<=current; year++){
			years.push_back(year);
		}  
		if (projection){
			for (int year=(current+1); year<=final; year++){
				years.push_back(year);}
		}
		vector<int> initial_year;
        initial_year.push_back(initial);
		for (int i=1; i<estimation_section.population_section->annual_cycle->selectivity_names.size();i++){
			std::string selectivity_name = estimation_section.population_section->annual_cycle->selectivity_names[i];
			if(estimation_section.population_section->annual_cycle->selectivities[selectivity_name]->is_selectivity_time_varying(estimation_section.population_section->state)){
				selectivity_parameters.push_back(years);
			} else {
				selectivity_parameters.push_back(initial_year);
			}
		}
	}

	mark_recapture_X = o.get_bool("quantities.mark_recapture_X",0);
	mark_recapture_P = o.get_bool("quantities.mark_recapture_P",0);
	mark_recapture_neg_log_likelihoods = o.get_bool("quantities.mark_recapture_neg_log_likelihoods",0);

	fits = o.get_bool("quantities.fits",0);
	resids = o.get_bool("quantities.resids",0);
	pearson_resids = o.get_bool("quantities.pearson_resids",0);
	normalised_resids = o.get_bool("quantities.normalised_resids",0);
	pseudo_observations = new Observations_dataset<double,dvector,dmatrix>(*(estimation_section.population_section),o,1);
	original_observations = estimation_section.observations_dataset;
  
}

Quantity_requests::~Quantity_requests(){
  // delete the pseudo-observations dataset
  DEBUG2("~Quantity_requests");
  delete pseudo_observations;
  
}

void Quantity_results::get(Quantity_requests& quantity_requests, Estimation_section<double,dvector,dmatrix>& estimation){
  // Empty the results object. Switch from the original observations
  // to the pseudo-observations, place any necessary requests with the population section, run it,
  // calculate the pseudo-fits, extract the various results, and put back the original observations.
  //
  // When you use this function, MAKE SURE you have already inserted the free parameter values
  // by estimation.free_parameters->set() and estimation.insert_free_parameters().
  //
  // Note, this function does change the population section -
  // you will want to call set_annual_cycle() before running it again afterwards.
	DEBUG0("Quantity_results::get");
	empty();
	Basic_population_section<double,dvector,dmatrix> *population_section = estimation.population_section; // for shorthand
  // Extract nuisance q's, fits, resids if requested
  // (before we ditch the original Observations_dataset)
  // In this case we need to rerun the model
	if (quantity_requests.nuisance_qs  || 
		quantity_requests.fits || quantity_requests.resids || quantity_requests.pearson_resids || quantity_requests.normalised_resids ||
		quantity_requests.mark_recapture_X || quantity_requests.mark_recapture_P || quantity_requests.mark_recapture_neg_log_likelihoods){
		population_section->run_model(quantity_requests.current,estimation.p,estimation.e);
		if (quantity_requests.nuisance_qs){
			estimation.qs->get_nuisance_qs(*population_section);
			for(int i=0;i<estimation.qs->q_names.size();i++){
				std::string q_name = estimation.qs->q_names[i];
				if(estimation.qs->method[q_name]=="nuisance"){
					nuisance_qs_names.push_back(q_name);
				}
			}
			if (nuisance_qs_names.size()==0){
				fatal("nuisance q's have been requested as an output quantity, but there is no q defined as nuisance parameters");
			}
			for (int i=0; i<nuisance_qs_names.size(); i++){
                nuisance_qs.push_back(estimation.qs->q[nuisance_qs_names[i]]);
            }
        }
        if (quantity_requests.fits || quantity_requests.resids || quantity_requests.pearson_resids || quantity_requests.normalised_resids ||
			quantity_requests.mark_recapture_X || quantity_requests.mark_recapture_P || quantity_requests.mark_recapture_neg_log_likelihoods){
                estimation.observations_dataset->calculate_fits(*population_section);
				if (quantity_requests.fits || quantity_requests.resids || quantity_requests.pearson_resids || quantity_requests.normalised_resids){
					for (int i=0; i<estimation.observations_dataset->obs.size(); i++){
                        if (estimation.observations_dataset->obs[i]->fits_resids_defined()){
                        if (quantity_requests.fits) fits.push_back(*(estimation.observations_dataset->obs[i]->fits));
                        if (quantity_requests.resids) resids.push_back(estimation.observations_dataset->obs[i]->get_resids());
                        if (quantity_requests.pearson_resids) pearson_resids.push_back(estimation.observations_dataset->obs[i]->get_pearson_resids());
                        if (quantity_requests.normalised_resids){
                                  if (estimation.observations_dataset->obs[i]->objective->normalised_resids_defined()){
                                          normalised_resids.push_back(estimation.observations_dataset->obs[i]->get_normalised_resids());
                                          normalised_resids_exist.push_back(1);
                          } else {
                                          normalised_resids.push_back(dmatrix());
                                          normalised_resids_exist.push_back(0);
                                  }
                        }
                        fits_exist.push_back(1);
                        fits_resids_labels.push_back(estimation.observations_dataset->obs[i]->label);
                        fits_resids_years.push_back(*(estimation.observations_dataset->obs[i]->years));
                        } else { // these observations have no fits or residuals
                                if (quantity_requests.fits) fits.push_back(dmatrix());
                                if (quantity_requests.resids) resids.push_back(dmatrix());
                                if (quantity_requests.pearson_resids) pearson_resids.push_back(dmatrix());
                                if (quantity_requests.normalised_resids){
                                        normalised_resids.push_back(dmatrix());
                                        normalised_resids_exist.push_back(0);
                                }
                                fits_exist.push_back(0);
                                fits_resids_labels.push_back("");
                                fits_resids_years.push_back(dvector());
                        }
					}
				}
				if(quantity_requests.mark_recapture_X || quantity_requests.mark_recapture_P || quantity_requests.mark_recapture_neg_log_likelihoods){
					for (int i=0; i<estimation.observations_dataset->obs.size(); i++){
                        if (estimation.observations_dataset->obs[i]->is_mark_recapture()){
							if(quantity_requests.mark_recapture_X){ 
								mark_recapture_X.push_back(estimation.observations_dataset->obs[i]->get_mark_recapture_X());
								mark_recapture_X_years.push_back(estimation.observations_dataset->obs[i]->get_mark_recapture_X_years());
							}
							if(quantity_requests.mark_recapture_P){
								mark_recapture_P.push_back(estimation.observations_dataset->obs[i]->get_mark_recapture_P());
								mark_recapture_P_years.push_back(estimation.observations_dataset->obs[i]->get_mark_recapture_P_years());
							}
							if(quantity_requests.mark_recapture_neg_log_likelihoods){
								mark_recapture_neg_log_likelihoods.push_back(estimation.observations_dataset->obs[i]->get_mark_recapture_neg_log_likelihoods());
								mark_recapture_neg_log_likelihoods_years.push_back(estimation.observations_dataset->obs[i]->get_mark_recapture_neg_log_likelihoods_years());
							}

							mark_recapture_labels.push_back(estimation.observations_dataset->obs[i]->label);
						    mark_recapture_banded_no.push_back(estimation.observations_dataset->obs[i]->get_mark_recapture_banded_no());
						}
					}
				}
		}
	}

	// Switch from the original Observations_dataset to the pseudo-observations
	estimation.observations_dataset = quantity_requests.pseudo_observations;
	// Place any requests for results which will be needed from the Population_section
	quantity_requests.set_request_parameters(estimation.p);
	estimation.observations_dataset->set_request_parameters(estimation.p);
	population_section->set_requests(estimation.p);
	// Run the population section
	if (quantity_requests.projection){
		population_section->run_model(quantity_requests.final,estimation.p,estimation.e);
	} else {
		population_section->run_model(quantity_requests.current,estimation.p,estimation.e);
	}
	// Extract any requested parameter values from the population Parameter_set
	// if they're not in there, look in the free parameters object instead
  
	for (int i=0; i<quantity_requests.scalar_parameters.size(); i++){
		std::string parname = quantity_requests.scalar_parameters[i];
		if (estimation.p.present(parname)){
			scalar_parameters.push_back(estimation.p.get_estimable(parname));
		} else {
		int index = pos(estimation.free_parameters->scalar_parameter_names,parname);
		if (index < 0) {
 			fatal("Failed to find the scalar parameter " + parname + " which should be printed out\n");
		}
		scalar_parameters.push_back(estimation.free_parameters->get_scalar(index));
		}
	}
	for (int i=0; i<quantity_requests.vector_parameters.size(); i++){
		vector_parameters.push_back(estimation.p.get_estimable_vector(quantity_requests.vector_parameters[i]));
	}

	for (int i=0; i<quantity_requests.base_parameters.size(); i++){
		dvector year_blocks = quantity_requests.base_parameters_year_blocks[i];
		dvector base_parameter(1,year_blocks.size());
		for(int j=1; j<=base_parameter.size();j++){
			base_parameter[j]=estimation.population_section->state.base_parameters[quantity_requests.base_parameters[i]]->get(year_blocks[j]);
		}
		base_parameters.push_back(base_parameter);
	}
	
	for (int i=0; i<quantity_requests.derived_parameters.size(); i++){
		Derived_parameter<double,dvector,dmatrix>* dp = estimation.population_section->state.derived_parameters[quantity_requests.derived_parameters[i]];
		dvector derived_parameter(1,quantity_requests.derived_parameters_years[i].size());
		for (int j = 0;j <quantity_requests.derived_parameters_years[i].size();j++){
			int year = quantity_requests.derived_parameters_years[i][j];
			derived_parameter[j+1] = dp->get(year);
		}
		derived_parameters.push_back(derived_parameter);
	}

	n_fisheries = population_section->annual_cycle->n_fisheries;
	fishery_names.resize(n_fisheries);
	for (int i=0; i<n_fisheries; i++){
		fishery_names[i] = population_section->annual_cycle->fishery_names[i+1];}

	if(quantity_requests.lambda){
      lambda=population_section->results.lambda;
	}
  // get actual bycatches for the requested years for each stock
	if (quantity_requests.actual_catches.size() > 0){
		dvector catches_by_year(1,quantity_requests.actual_catches.size());
		for (int i=0; i<n_fisheries; i++){
			std::string fishery = fishery_names[i];
			for (int j=0; j<quantity_requests.actual_catches.size(); j++){
				int year = quantity_requests.actual_catches[j];
				catches_by_year[j+1] = population_section->results.actual_catches[year][fishery];
			}
			actual_catches.push_back(catches_by_year);
		}
	}

	if (quantity_requests.fishing_pressures.size() > 0){
		dvector pressures_by_year(1,quantity_requests.fishing_pressures.size());
		for (int i=0; i<n_fisheries; i++){
			std::string fishery = fishery_names[i];
			for (int j=0; j<quantity_requests.fishing_pressures.size(); j++){
				int year = quantity_requests.fishing_pressures[j];
				pressures_by_year[j+1] = population_section->results.fishing_pressure[year][fishery];
			}
			fishing_pressures.push_back(pressures_by_year);
		}
	}
	if (quantity_requests.initialisation_parameters.size() > 0){
			initialisation_parameters.push_back(population_section->annual_cycle->initialisation->get_initialisation_parameters(population_section->state,population_section->annual_cycle->initial-1));
	}
	if (quantity_requests.initialisation_at_class.size() > 0) {
			initialisation_at_class.push_back(population_section->annual_cycle->initialisation->get_initialisation_at_class(population_section->state,population_section->annual_cycle->initial-1));
	}

    if (quantity_requests.recruitment_at_class.size() > 0){
		recruitment_classes=estimation.p.get_vector_of_strings("recruitment.classes"); 
		for (int i=0; i<quantity_requests.recruitment_at_class.size(); i++){
			int year = quantity_requests.recruitment_at_class[i];
			recruitment_at_class.push_back(population_section->annual_cycle->recruitment->get_recruitment_at_class(population_section->state,year));
		}
	}

    if (quantity_requests.survival_at_class.size() > 0){
		for (int i=0; i<quantity_requests.survival_at_class.size(); i++){
			int year = quantity_requests.survival_at_class[i];
			std::vector<dvector> survival_at_class_by_year;
			for (int j=1;j<=quantity_requests.time_steps;j++){
				survival_at_class_by_year.push_back(population_section->annual_cycle->mortality[j]->get_survival_at_class(population_section->state,year));
			}
			survival_at_class.push_back(survival_at_class_by_year);
		}
	 }

	 if (quantity_requests.survival_parameters.size() > 0){
		for (int i=0; i<quantity_requests.survival_parameters.size(); i++){
			int year = quantity_requests.survival_parameters[i];
			for (int j=1;j<=quantity_requests.time_steps;j++){
				if (population_section->annual_cycle->mortality[j]->survival_parameters_defined()){
					survival_parameters.push_back(population_section->annual_cycle->mortality[j]->get_survival_parameters(population_section->state,year));
					break;
				}
			}
		}
	 }
     if (quantity_requests.total_survival_at_class.size() > 0){
		for (int i=0; i<quantity_requests.total_survival_at_class.size(); i++){
			int year = quantity_requests.total_survival_at_class[i];
			std::vector<dvector> total_survival_at_class_by_year;
			for (int j=1;j<=quantity_requests.time_steps;j++){
				total_survival_at_class_by_year.push_back(population_section->results.total_survival_at_class[year][j]);
			}
			total_survival_at_class.push_back(total_survival_at_class_by_year);
		}
	 }

     if (quantity_requests.transition_at_class.size() > 0){
		for (int i=0; i<quantity_requests.transition_at_class.size(); i++){
			int year = quantity_requests.transition_at_class[i];
			transition_at_class.push_back(population_section->annual_cycle->transition->get_transition_at_class(population_section->state,year));
		}
	 }

	 if (quantity_requests.transition_parameters.size() > 0){
		for (int i=0; i<quantity_requests.transition_parameters.size(); i++){
			int year = quantity_requests.transition_parameters[i];
			transition_parameters.push_back(population_section->annual_cycle->transition->get_transition_parameters(population_section->state,year));
		}
	 }

	if(quantity_requests.resight_p_at_class.size() >0 ||quantity_requests.resight_p_parameters.size() >0){
		for (int i=1; i<=estimation.population_section->annual_cycle->resight_p_names.size()-1; i++){		
			std::string name=estimation.population_section->annual_cycle->resight_p_names[i];
			resight_p_names.push_back(name);
			Resight_p<double,dvector,dmatrix>* resight_p = estimation.population_section->annual_cycle->resight_ps[name];
			if(quantity_requests.resight_p_at_class.size() >0){
				std::vector<dvector> at_class_by_name;
				for(int y=1;y<=quantity_requests.resight_p_at_class[i-1].size();y++){
					int year = quantity_requests.resight_p_at_class[i-1][y-1];
					at_class_by_name.push_back(resight_p->get_resight_p_at_class(estimation.population_section->state,year));
				}
				resight_p_at_class.push_back(at_class_by_name);
			}
			if(quantity_requests.resight_p_parameters.size() >0){
				std::vector<dvector> parameters_by_name;
				for(int y=1;y<=quantity_requests.resight_p_parameters[i-1].size();y++){
					int year = quantity_requests.resight_p_parameters[i-1][y-1];
					parameters_by_name.push_back(resight_p->get_resight_p_parameters(estimation.population_section->state,year));
				}
				resight_p_parameters.push_back(parameters_by_name);
			}

		}
	}

	if(quantity_requests.selectivity_at_class.size() >0 ||quantity_requests.selectivity_parameters.size() >0){
		for (int i=1; i<=estimation.population_section->annual_cycle->selectivity_names.size()-1; i++){		
			std::string name=estimation.population_section->annual_cycle->selectivity_names[i];
			selectivity_names.push_back(name);
			Selectivity<double,dvector,dmatrix>* selectivity = estimation.population_section->annual_cycle->selectivities[name];
			if(quantity_requests.selectivity_at_class.size() >0){
				std::vector<dvector> at_class_by_name;
				for(int y=1;y<=quantity_requests.selectivity_at_class[i-1].size();y++){
					int year = quantity_requests.selectivity_at_class[i-1][y-1];
					at_class_by_name.push_back(selectivity->get_selectivity_at_class(estimation.population_section->state,year));
				}
				selectivity_at_class.push_back(at_class_by_name);
			}
			if(quantity_requests.selectivity_parameters.size() >0){
				std::vector<dvector> parameters_by_name;
				for(int y=1;y<=quantity_requests.selectivity_parameters[i-1].size();y++){
					int year = quantity_requests.selectivity_parameters[i-1][y-1];
					parameters_by_name.push_back(selectivity->get_selectivity_parameters(estimation.population_section->state,year));
				}
				selectivity_parameters.push_back(parameters_by_name);
			}

		}
	}

	// Extract the pseudo-fits
	estimation.observations_dataset->calculate_fits(*population_section);
	for (int i=0; i<estimation.observations_dataset->obs.size(); i++){
		pseudofits.push_back(*(estimation.observations_dataset->obs[i]->fits));
		pseudofits_labels.push_back(estimation.observations_dataset->obs[i]->label);
		pseudofits_years.push_back(*(estimation.observations_dataset->obs[i]->years));
	}
	// switch back to the original observations dataset
	estimation.observations_dataset = quantity_requests.original_observations;
   
	}

void Quantity_results::empty(){
  DEBUG2("Quantity_results::empty");
  scalar_parameters = std::vector<double>();
  vector_parameters = std::vector<dvector>();
  base_parameters = std::vector<dvector>();
  derived_parameters = std::vector<dvector>();
  nuisance_qs = std::vector<double>();
  nuisance_qs_names = std::vector<std::string>();
  actual_catches = std::vector<dvector>();
  fishing_pressures = std::vector<dvector>();
  initialisation_at_class = std::vector<dvector>();
  initialisation_parameters = std::vector<dvector>();
  recruitment_at_class = std::vector<dvector>();
  recruitment_classes = std::vector<string>();
  survival_at_class = std::vector<std::vector<dvector> >();
  survival_parameters = std::vector<dvector>();
  total_survival_at_class = std::vector<std::vector<dvector> >();
  transition_at_class = std::vector<dmatrix>();
  transition_parameters = std::vector<dvector>();
  resight_p_at_class = std::vector<std::vector<dvector> >();
  resight_p_parameters = std::vector<std::vector<dvector> >();
  resight_p_names = std::vector<string>();
  selectivity_at_class = std::vector<std::vector<dvector> >();
  selectivity_parameters = std::vector<std::vector<dvector> >();
  selectivity_names = std::vector<string>();

  fits = std::vector<dmatrix>();
  resids = std::vector<dmatrix>();
  pearson_resids = std::vector<dmatrix>();
  normalised_resids = std::vector<dmatrix>();
  normalised_resids_exist = std::vector<int>();
  fits_exist = std::vector<int>();
  fits_resids_labels = std::vector<std::string>();
  fits_resids_years = std::vector<dvector>();

  mark_recapture_X=std::vector<std::vector<dmatrix> >();
  mark_recapture_P=std::vector<std::vector<std::vector<dvector> > >();
  mark_recapture_banded_no=std::vector<dvector>();
  mark_recapture_X_years=std::vector<dvector>();
  mark_recapture_P_years=std::vector<std::vector<dvector> >();
  mark_recapture_labels=std::vector<std::string>();

  fishery_names = std::vector<std::string>();
  pseudofits = std::vector<dmatrix>();
  pseudofits_labels = std::vector<std::string>();
  pseudofits_years = std::vector<dvector>();

}

std::string Quantity_results::make_header(Quantity_requests& quantity_requests){
  // Create a string containing the header row of a table of quantity values, in which
  // each row is generated by Quantity_results::make_vector(). Should have already called get().
  DEBUG1("Quantity_results::make_header");
  n_quantities = 0;
  std::string result= "";
  for (int i=0; i<scalar_parameters.size(); i++){
    result += (quantity_requests.scalar_parameters[i] + " ");
    n_quantities++;
  }
  for (int i=0; i<vector_parameters.size(); i++){
    for (int j=1; j<=vector_parameters[i].size(); j++){
      result += (quantity_requests.vector_parameters[i] + "[" + itos(j) + "] ");
      n_quantities++;
    }
  }
  for (int i=0; i<quantity_requests.base_parameters.size(); i++){
	  for (int j=1; j<=quantity_requests.base_parameters_year_blocks[i].size(); j++){
		result += (quantity_requests.base_parameters[i] + "[" + itos(quantity_requests.base_parameters_year_blocks[i][j]) + "] ");
		n_quantities++;
    }
  }
  for (int i=0; i<quantity_requests.derived_parameters.size(); i++){
    for (int j=0; j<quantity_requests.derived_parameters_years[i].size(); j++){
      result += (quantity_requests.derived_parameters[i] + "[" + itos(quantity_requests.derived_parameters_years[i][j]) + "] ");
      n_quantities++;
    }
  }
  
  for (int i=0; i<nuisance_qs.size(); i++){
    result += "q[" + nuisance_qs_names[i] + "] ";
    n_quantities++;
  }

  if (actual_catches.size() > 0){
      if (n_fisheries == 1){
        for (int j=0; j<quantity_requests.actual_catches.size(); j++){
          result += ("catch[" + itos(quantity_requests.actual_catches[j]) + "] ");
          n_quantities++;
        }
	  } else {
        for (int i=0; i<n_fisheries; i++){
          for (int j=0; j<quantity_requests.actual_catches.size(); j++){
            result += ("catch[" + fishery_names[i] + "][" + itos(quantity_requests.actual_catches[j]) + "] ");
            n_quantities++;
          }
        }
	  }
  }


  if (fishing_pressures.size() > 0){
    if (n_fisheries == 1){
      for (int j=0; j<quantity_requests.fishing_pressures.size(); j++){
        result += ("fishing_pressure[" + itos(quantity_requests.fishing_pressures[j]) + "] ");
        n_quantities++;
      }
    } else {
      for (int i=0; i<n_fisheries; i++){
        for (int j=0; j<quantity_requests.fishing_pressures.size(); j++){
          result += ("fishing_pressure[" + fishery_names[i] + "][" + itos(quantity_requests.fishing_pressures[j]) + "] ");
          n_quantities++;
        }
      }
    }
  }

	if(quantity_requests.lambda){
		result += "lambda ";
		n_quantities++;
	}
	if(quantity_requests.initialisation_at_class.size() > 0){
		for (int i=1; i<=initialisation_at_class[0].size(); i++){
			result += ("initialisation_at_class[" + itos(i) + "] ");
			n_quantities++;
		}
	}
	if(quantity_requests.initialisation_parameters.size() > 0){
		for (int i=1; i<=initialisation_parameters[0].size(); i++){
			result += ("initialisation_parameters[" + itos(i) + "] ");
			n_quantities++;
		}
	}

	for (int i=0; i<recruitment_at_class.size(); i++){
		for(int j=0; j< recruitment_classes.size();j++){
			result += ("recruitment_at_class[" + itos(quantity_requests.recruitment_at_class[i]) + "][" + recruitment_classes[j] + "] ");
			n_quantities++;
		}
	}

	for (int i=0; i<survival_at_class.size(); i++){
		for(int j=0; j< survival_at_class[i].size();j++){
			for(int k=1; k<=survival_at_class[i][j].size();k++){
				result += ("survival_at_class[" + itos(quantity_requests.survival_at_class[i]) + "][" + itos(j+1) + "]["+itos(k)+"] ");
				n_quantities++;
			}
		}
	}
	for (int i=0; i<survival_parameters.size(); i++){
		for(int j=1; j<= survival_parameters[i].size();j++){
			result += ("survival_parameters[" + itos(quantity_requests.survival_parameters[i]) + "][" + itos(j) + "] ");
			n_quantities++;
		}
	}
	for (int i=0; i<total_survival_at_class.size(); i++){
		for(int j=0; j< total_survival_at_class[i].size();j++){
			for(int k=1; k<=total_survival_at_class[i][j].size();k++){
				result += ("total_survival_at_class[" + itos(quantity_requests.total_survival_at_class[i]) + "][" + itos(j) + "]["+itos(k)+"] ");
				n_quantities++;
			}
		}
	}
	for (int i=0; i<transition_at_class.size(); i++){
		for(int j=1; j<= transition_at_class[i].rowsize();j++){
			for(int k=1; k<=transition_at_class[i].colsize();k++){
				result += ("transition_at_class[" + itos(quantity_requests.transition_at_class[i]) + "][" + itos(j) + "]["+itos(k)+"] ");
				n_quantities++;
			}
		}
	}
	for (int i=0; i<transition_parameters.size(); i++){
		for(int j=1; j<= transition_parameters[i].size();j++){
			result += ("transition_parameters[" + itos(quantity_requests.transition_parameters[i]) + "][" + itos(j) + "] ");
			n_quantities++;
		}
	}

	for (int i=0;i<resight_p_at_class.size();i++){
		for (int j=0; j<resight_p_at_class[i].size();j++){
			for(int k=1;k<=resight_p_at_class[i][j].size();k++){
				result += ("resight_p_at_class[" + resight_p_names[i] + "][" + itos(quantity_requests.resight_p_at_class[i][j]) + "]["+itos(k)+"] ");
				n_quantities++;
			}
		}
	}

	for (int i=0;i<resight_p_parameters.size();i++){
		for (int j=0; j<resight_p_parameters[i].size();j++){
			for(int k=1;k<=resight_p_parameters[i][j].size();k++){
				result += ("resight_p_parameters[" + resight_p_names[i] + "][" + itos(quantity_requests.resight_p_parameters[i][j]) + "]["+itos(k)+"] ");
				n_quantities++;
			}
		}
	}

	for (int i=0;i<selectivity_at_class.size();i++){
		for (int j=0; j<selectivity_at_class[i].size();j++){
			for(int k=1;k<=selectivity_at_class[i][j].size();k++){
				result += ("selectivity_at_class[" + selectivity_names[i] + "][" + itos(quantity_requests.selectivity_at_class[i][j]) + "]["+itos(k)+"] ");
				n_quantities++;
			}
		}
	}
	for (int i=0;i<selectivity_parameters.size();i++){
		for (int j=0; j<selectivity_parameters[i].size();j++){
			for(int k=1;k<=selectivity_parameters[i][j].size();k++){
				result += ("selectivity_parameters[" + selectivity_names[i] + "][" + itos(quantity_requests.selectivity_parameters[i][j]) + "]["+itos(k)+"] ");
				n_quantities++;
			}
		}
	}

  for (int i=0; i<fits.size(); i++){
        if (fits_exist[i]){
          for (int j=1; j<=fits[i].rowsize(); j++){
                  int year = (int) fits_resids_years[i][j];
                  if (year <= quantity_requests.current || quantity_requests.projection){
                          for (int k=1; k<=fits[i].colsize(); k++){
                                result += (fits_resids_labels[i] + ".fits[" + itos(year) + "][" + itos(k) + "] ");
                    n_quantities++;
                          }
                  }
          }
    }
  }
  for (int i=0; i<resids.size(); i++){
        if (fits_exist[i]){
          for (int j=1; j<=resids[i].rowsize(); j++){
                  int year = (int) fits_resids_years[i][j];
                  if (year <= quantity_requests.current || quantity_requests.projection){
                          for (int k=1; k<=resids[i].colsize(); k++){
                                result += (fits_resids_labels[i] + ".resids[" + itos(year) + "][" + itos(k) + "] ");
                    n_quantities++;
                          }
                  }
          }
    }
  }
  for (int i=0; i<pearson_resids.size(); i++){
        if (fits_exist[i]){
          for (int j=1; j<=pearson_resids[i].rowsize(); j++){
                  int year = (int) fits_resids_years[i][j];
                  if (year <= quantity_requests.current || quantity_requests.projection){
                          for (int k=1; k<=pearson_resids[i].colsize(); k++){
                                result += (fits_resids_labels[i] + ".pearson_resids[" + itos(year) + "][" + itos(k) + "] ");
                    n_quantities++;
                          }
                  }
          }
     }
  }
  for (int i=0; i<normalised_resids.size(); i++){
        if (normalised_resids_exist[i]){
          for (int j=1; j<=normalised_resids[i].rowsize(); j++){
                  int year = (int) fits_resids_years[i][j];
                  if (year <= quantity_requests.current || quantity_requests.projection){
                          for (int k=1; k<=normalised_resids[i].colsize(); k++){
                                result += (fits_resids_labels[i] + ".normalised_resids[" + itos(year) + "][" + itos(k) + "] ");
                    n_quantities++;
                          }
                  }
          }
    }
  }
  for (int i=0; i<pseudofits.size(); i++){
    for (int j=1; j<=pseudofits[i].rowsize(); j++){
      int year = (int) pseudofits_years[i][j];
      if (year <= quantity_requests.current || quantity_requests.projection){
        for (int k=1; k<=pseudofits[i].colsize(); k++){
          result += (pseudofits_labels[i] + "[" + itos(year) + "][" + itos(k) + "] ");
          n_quantities++;
        }
      }
    }
  }


  return result;
}

dvector Quantity_results::make_vector(Quantity_requests& quantity_requests){
  // Create a dvector containing all the quantity values, to be used in a table headed by
  // a string generated by make_header(). get() should have already been called.
  DEBUG1("Quantity_results::make_vector");
  dvector result(1,n_quantities);
  int count = 1;
  for (int i=0; i<scalar_parameters.size(); i++){
    result[count++] = scalar_parameters[i];
  }
  for (int i=0; i<vector_parameters.size(); i++){
    for (int j=1; j<=vector_parameters[i].size(); j++){
      result[count++] = vector_parameters[i][j];
    }
  }
  for (int i=0; i<base_parameters.size(); i++){
    for (int j=1; j<=base_parameters[i].size(); j++){
      result[count++] = base_parameters[i][j];
    }
  }
  for (int i=0; i<derived_parameters.size(); i++){
    for (int j=1; j<=derived_parameters[i].size(); j++){
       result[count++] = derived_parameters[i][j];
    }
  }

  if (nuisance_qs.size() > 0){
    for (int i=0; i<nuisance_qs.size(); i++){
      result[count++] = nuisance_qs[i];
    }
  }
  if (actual_catches.size() > 0){
      for (int i=0; i<n_fisheries; i++){
        for (int j=actual_catches[i].indexmin(); j<=actual_catches[i].indexmax(); j++){
          result[count++] = actual_catches[i][j];
        }
      }
    }
  if (fishing_pressures.size() > 0){
    for (int i=0; i<n_fisheries; i++){
      for (int j=fishing_pressures[i].indexmin(); j<=fishing_pressures[i].indexmax(); j++){
        result[count++] = fishing_pressures[i][j];
      }
    }
  }

	if(quantity_requests.lambda){
		result[count++] = lambda;
	}
	if(quantity_requests.initialisation_at_class.size() > 0){
		for (int i=1; i<=initialisation_at_class[0].size(); i++){
			result[count++] = initialisation_at_class[0][i];
		}
	}
	if(quantity_requests.initialisation_parameters.size() > 0){
		for (int i=1; i<=initialisation_parameters[0].size(); i++){
			result[count++] = initialisation_parameters[0][i];
		}
	}


	for (int i=0; i<recruitment_at_class.size(); i++){
		for(int j=1; j<= recruitment_at_class[i].size();j++){
			result[count++]= recruitment_at_class[i][j];
		}
	}
	for (int i=0; i<survival_at_class.size(); i++){
		for(int j=0; j< survival_at_class[i].size();j++){
			for(int k=1; k<=survival_at_class[i][j].size();k++)
				result[count++]= survival_at_class[i][j][k];
		}
	}
	for (int i=0; i<survival_parameters.size(); i++){
		for(int j=1; j<= survival_parameters[i].size();j++){
			result[count++]=survival_parameters[i][j];
		}
	}
	for (int i=0; i<total_survival_at_class.size(); i++){
		for(int j=0; j< total_survival_at_class[i].size();j++){
			for(int k=1; k<=total_survival_at_class[i][j].size();k++)
				result[count++]= total_survival_at_class[i][j][k];
		}
	}
	for (int i=0; i<transition_at_class.size(); i++){
		for(int j=1; j<= transition_at_class[i].rowsize();j++){
			for(int k=1; k<=transition_at_class[i].colsize();k++)
				result[count++]= transition_at_class[i][j][k];
		}
	}
	for (int i=0; i<transition_parameters.size(); i++){
		for(int j=1; j<= transition_parameters[i].size();j++){
			result[count++]= transition_parameters[i][j];		
		}
	}

	for (int i=0;i<resight_p_at_class.size();i++){
		for (int j=0; j<resight_p_at_class[i].size();j++){
			for(int k=1;k<=resight_p_at_class[i][j].size();k++){
				result[count++]= resight_p_at_class[i][j][k];		
			}
		}
	}

	for (int i=0;i<resight_p_parameters.size();i++){
		for (int j=0; j<resight_p_parameters[i].size();j++){
			for(int k=1;k<=resight_p_parameters[i][j].size();k++){
				result[count++]= resight_p_parameters[i][j][k];				}
		}
	}

	for (int i=0;i<selectivity_at_class.size();i++){
		for (int j=0; j<selectivity_at_class[i].size();j++){
			for(int k=1;k<=selectivity_at_class[i][j].size();k++){
				result[count++]= selectivity_at_class[i][j][k];		
			}
		}
	}
	for (int i=0;i<selectivity_parameters.size();i++){
		for (int j=0; j<selectivity_parameters[i].size();j++){
			for(int k=1;k<=selectivity_parameters[i][j].size();k++){
				result[count++]= selectivity_parameters[i][j][k];		
			}
		}
	}

  for (int i=0; i<fits.size(); i++){
   if (fits_exist[i]){
    for (int j=1; j<=fits[i].rowsize(); j++){
      int year = (int) fits_resids_years[i][j];
      if (year <= quantity_requests.current || quantity_requests.projection){
        for (int k=1; k<=fits[i].colsize(); k++){
          result[count++] = fits[i][j][k];
        }
      }
    }
   }
  }
  for (int i=0; i<resids.size(); i++){
   if (fits_exist[i]){
    for (int j=1; j<=resids[i].rowsize(); j++){
      int year = (int) fits_resids_years[i][j];
      if (year <= quantity_requests.current || quantity_requests.projection){
        for (int k=1; k<=resids[i].colsize(); k++){
          result[count++] = resids[i][j][k];
        }
      }
    }
   }
  }
  for (int i=0; i<pearson_resids.size(); i++){
   if (fits_exist[i]){
    for (int j=1; j<=pearson_resids[i].rowsize(); j++){
      int year = (int) fits_resids_years[i][j];
      if (year <= quantity_requests.current || quantity_requests.projection){
        for (int k=1; k<=pearson_resids[i].colsize(); k++){
          result[count++] = pearson_resids[i][j][k];
        }
      }
    }
   }
  }
  for (int i=0; i<normalised_resids.size(); i++){
          if (normalised_resids_exist[i]){
    for (int j=1; j<=normalised_resids[i].rowsize(); j++){
      int year = (int) fits_resids_years[i][j];
      if (year <= quantity_requests.current || quantity_requests.projection){
        for (int k=1; k<=normalised_resids[i].colsize(); k++){
          result[count++] = normalised_resids[i][j][k];
        }
      }
    }
      }
  }
  
  for (int i=0; i<pseudofits.size(); i++){
	  
    for (int j=1; j<=pseudofits[i].rowsize(); j++){
		int year = (int) pseudofits_years[i][j];
		if (year <= quantity_requests.current || quantity_requests.projection){
        for (int k=1; k<=pseudofits[i].colsize(); k++){
          result[count++] = pseudofits[i][j][k];
        }
      }
    }
  }
 

  return result;
}




void Quantity_results::print(Quantity_requests& quantity_requests, ostream& out){
  DEBUG2("Quantity_results::print");
  
  if (quantity_requests.scalar_parameters.size() > 0){
     out << "* scalar parameter values\n";
     for (int i=0; i<scalar_parameters.size(); i++){
         out << quantity_requests.scalar_parameters[i] << ' ' << scalar_parameters[i] << '\n';
     }
     out << '\n';
  }
  if (quantity_requests.vector_parameters.size() > 0){
     out << "* vector parameter values\n";
     for (int i=0; i<vector_parameters.size(); i++){
         out << quantity_requests.vector_parameters[i] << ' ' << vector_parameters[i] << '\n';
     }
     out << '\n';
  }
  if (quantity_requests.base_parameters.size() > 0){
     out << "* base parameter values\n";
	 out <<base_parameters.size()<<"\n";
     for(int i=0; i<base_parameters.size(); i++){
         out << quantity_requests.base_parameters[i] << '\n';
		 out <<"year"<<' '<<quantity_requests.base_parameters_year_blocks[i]<<"\n";
 		 out << base_parameters[i] << '\n';
     }
     out << '\n';
  }
  if (quantity_requests.derived_parameters.size() > 0){
     out << "* derived parameter values\n";
	 out <<derived_parameters.size()<<"\n";
     for (int i=0; i<derived_parameters.size(); i++){
         out << quantity_requests.derived_parameters[i] << '\n';
		 out << "year " << quantity_requests.derived_parameters_years[i]<<'\n';
		 out << derived_parameters[i] << '\n'; 
     } 
	 out << '\n';
  }

  if (quantity_requests.nuisance_qs){
    out << "* Nuisance q's\n";
    for (int i=0; i<nuisance_qs.size(); i++){
      out << nuisance_qs_names[i] << ' ' << nuisance_qs[i] << '\n';
    }
    out << '\n';
  }
  
  if(quantity_requests.lambda){
      out << "* lambda\n";
      out << lambda << '\n';
  }

  if (quantity_requests.actual_catches.size() > 0){
      out << "* actual_catches\n";
      if (n_fisheries == 1){
		out <<"1"<<"\n";
		out <<"1"<<"\n";
		out << "year"<<' '<<quantity_requests.actual_catches<<"\n";
        out << actual_catches[0] << '\n';
      } else {
		out <<fishery_names.size()<<"\n";
        for (int fishery=0; fishery<n_fisheries; fishery++){
          out << fishery_names[fishery] << '\n';
		  out << "year"<<' '<<quantity_requests.actual_catches<<"\n";
		  out << actual_catches[fishery] << '\n';
        }
      }
      out << "\n\n";
    }
    
  if (quantity_requests.fishing_pressures.size() > 0){
    out << "* fishing_pressures\n";
    if (n_fisheries == 1){
		out <<"1"<<"\n";
		out <<"1"<<"\n";
		out << "year"<<' '<<quantity_requests.actual_catches<<"\n";
        out << fishing_pressures[0] << '\n';
    } else {
		out <<fishery_names.size()<<"\n";
        for (int fishery=0; fishery<n_fisheries; fishery++){
          out << fishery_names[fishery] << '\n';
		  out << "year"<<' '<<quantity_requests.fishing_pressures<<"\n";
		  out << fishing_pressures[fishery] << '\n';
        }
    }
    out << "\n\n";
  }
	if (quantity_requests.initialisation_at_class.size() > 0){
		out <<"* initialisation_at_class\n";
		out <<"1" <<"\n";
		out <<"1" <<"\n";
		out <<"1" <<"\n";
		out <<"year " <<quantity_requests.initialisation_at_class[0]<<"\n";
		out<<initialisation_at_class[0]<<" ";
		out<<"\n";
	}
	if (quantity_requests.initialisation_parameters.size() > 0){
		out <<"* mapped initialisation_parameters\n";
		out <<"1" <<"\n";
		out <<"1" <<"\n";
		out <<"1" <<"\n";
		out <<"year " <<quantity_requests.initialisation_parameters[0]<<"\n";
		out<<initialisation_parameters[0];
		out<<"\n";
	}

	if (quantity_requests.recruitment_at_class.size() > 0){
		out << "* recruitment_at_class\n";
		out<<"1"<<"\n";
		out<<"1"<<"\n";
		out << quantity_requests.recruitment_at_class.size()<<"\n";
		
		//for (int _class=0;_class < recruitment_classes.size();_class++){
		//	out << recruitment_classes[_class]<<" ";
		//}
		for (int i=0; i<quantity_requests.recruitment_at_class.size(); i++){
			out << "year "<<quantity_requests.recruitment_at_class[i]<<"\n";
			out << recruitment_at_class[i];
			out << "\n";
		}
		out << "\n";
	}

	if (quantity_requests.survival_at_class.size() > 0){
		out << "* survival_at_class\n";
		out << "1"<<"\n";
		out << "1"<<"\n";
		out <<quantity_requests.survival_at_class.size()<<"\n";
		for (int i=0; i<quantity_requests.survival_at_class.size(); i++){
			out << "year "<<quantity_requests.survival_at_class[i]<<"\n";
			out <<quantity_requests.time_steps<<"\n";
			for (int j=0; j<quantity_requests.time_steps; j++){
				out << "step "<< j+1 << "\n";
				out << survival_at_class[i][j] <<"\n";
			}
		}
		out << "\n";
	}

	if (quantity_requests.survival_parameters.size() > 0){
		out << "* mapped survival parameters\n";
		out << "1"<<"\n";
		out << "1"<<"\n";
		out <<quantity_requests.survival_parameters.size()<<"\n";
		for (int i=0; i<quantity_requests.survival_parameters.size(); i++){
			out << "year "<<quantity_requests.survival_parameters[i]<<"\n";
			out << survival_parameters[i] <<"\n";
		}
		out << "\n";
	}

 	if (quantity_requests.total_survival_at_class.size() > 0){
		out << "* total_survival_at_class\n";
		out << "1"<<"\n";
		out << "1"<<"\n";
		out <<quantity_requests.total_survival_at_class.size()<<"\n";
		for (int i=0; i<quantity_requests.total_survival_at_class.size(); i++){
			out << "year "<<quantity_requests.total_survival_at_class[i]<<"\n";
			out <<quantity_requests.time_steps<<"\n";
			for (int j=0; j<quantity_requests.time_steps; j++){
				out << "step "<< j+1 << "\n";
				out << total_survival_at_class[i][j] <<"\n";
			}
		}
		out << "\n";
	}

	if (quantity_requests.transition_at_class.size() > 0){
		out << "* transition_at_class\n";
		out << "1"<<"\n";
		out << "1"<<"\n";
		out<<quantity_requests.transition_at_class.size()<<"\n";

		for (int i=0; i<quantity_requests.transition_at_class.size(); i++){
			out << "year "<<quantity_requests.transition_at_class[i]<<"\n";
			for(int j=transition_at_class[i].rowmin();j<=transition_at_class[i].rowmax();j++){
				out << transition_at_class[i][j]<<" ";
			}
			out<<"\n";
		}
		out << "\n";
	}

	if (quantity_requests.transition_parameters.size() > 0){
		out << "* mapped transition parameters\n";
		out << "1"<<"\n";
		out << "1"<<"\n";
		out<<quantity_requests.transition_parameters.size()<<"\n";
		for (int i=0; i<quantity_requests.transition_parameters.size(); i++){
			out << "year "<<quantity_requests.transition_parameters[i]<<"\n";
			out << transition_parameters[i] <<"\n";
		}
		out << "\n";
	}

	if (quantity_requests.resight_p_at_class.size() > 0){
		out << "* resight_p_at_class\n";
		cout <<resight_p_names.size()<<"\n";
		for (int i=0; i<resight_p_names.size();i++){;
			out <<resight_p_names[i]<<'\n';
			out <<quantity_requests.resight_p_at_class[i].size()<<"\n";
			for (int j=0; j<quantity_requests.resight_p_at_class[i].size(); j++){
				out << "year "<<quantity_requests.resight_p_at_class[i][j]<<"\n";
				out << resight_p_at_class[i][j] <<"\n";
			}
		}
		out << "\n";
	}

	if (quantity_requests.resight_p_parameters.size() > 0){
		out << "* mapped resight_p parameters\n";
		cout <<resight_p_names.size()<<"\n";
		for (int i=0; i<resight_p_names.size();i++){
			out <<resight_p_names[i]<<'\n';
			out <<quantity_requests.resight_p_parameters[i].size()<<"\n";
			for (int j=0; j<quantity_requests.resight_p_parameters[i].size(); j++){
				out << "year "<<quantity_requests.resight_p_parameters[i][j]<<"\n";
				out << resight_p_parameters[i][j] <<"\n";
			}
		}
		out << "\n";
	}

	if (quantity_requests.selectivity_at_class.size() > 0){
		out << "* selectivity_at_class\n";
		cout <<selectivity_names.size()<<"\n";
		for (int i=0; i<selectivity_names.size();i++){;
			out <<selectivity_names[i]<<'\n';
			out <<quantity_requests.selectivity_at_class[i].size()<<"\n";
			for (int j=0; j<quantity_requests.selectivity_at_class[i].size(); j++){
				out << "year "<<quantity_requests.selectivity_at_class[i][j]<<"\n";
				out << selectivity_at_class[i][j] <<"\n";
			}
		}
		out << "\n";
	}

	if (quantity_requests.selectivity_parameters.size() > 0){
		out << "* mapped selectivity parameters\n";
		cout <<selectivity_names.size()<<"\n";
		for (int i=0; i<selectivity_names.size();i++){
			out <<selectivity_names[i]<<'\n';
			out <<quantity_requests.selectivity_parameters[i].size()<<"\n";
			for (int j=0; j<quantity_requests.selectivity_parameters[i].size(); j++){
				out << "year "<<quantity_requests.selectivity_parameters[i][j]<<"\n";
				out << selectivity_parameters[i][j] <<"\n";
			}
		}
		out << "\n";
	}




  if (fits.size() > 0){
    for (int i=0; i<fits.size(); i++){
     if (fits_exist[i]){
      out << "* " << fits_resids_labels[i] << ".fits" << '\n';
      for (int j=1; j<=fits_resids_years[i].size(); j++){
        int year = (int) fits_resids_years[i][j];
        if (year <= quantity_requests.current || quantity_requests.projection){
          out << fits_resids_years[i][j] << "  " << fits[i][j] << '\n';
        }
      }
      out << "\n";
     }
    }
  }
  if (resids.size() > 0){
    for (int i=0; i<resids.size(); i++){
     if (fits_exist[i]){
      out << "* " << fits_resids_labels[i] << ".resids" << '\n';
      for (int j=1; j<=fits_resids_years[i].size(); j++){
        int year = (int) fits_resids_years[i][j];
        if (year <= quantity_requests.current || quantity_requests.projection){
          out << fits_resids_years[i][j] << "  " << resids[i][j] << '\n';
        }
      }
      out << "\n";
    }
   }
  }
  if (pearson_resids.size() > 0){
    for (int i=0; i<pearson_resids.size(); i++){
     if (fits_exist[i]){
      out << "* " << fits_resids_labels[i] << ".pearson_resids" << '\n';
      for (int j=1; j<=fits_resids_years[i].size(); j++){
        int year = (int) fits_resids_years[i][j];
        if (year <= quantity_requests.current || quantity_requests.projection){
          out << fits_resids_years[i][j] << "  " << pearson_resids[i][j] << '\n';
        }
      }
      out << "\n";
    }
   }
  }
  if (normalised_resids.size() > 0){
    for (int i=0; i<normalised_resids.size(); i++){
                if (normalised_resids_exist[i]){
      out << "* " << fits_resids_labels[i] << ".normalised_resids" << '\n';
      for (int j=1; j<=fits_resids_years[i].size(); j++){
        int year = (int) fits_resids_years[i][j];
        if (year <= quantity_requests.current || quantity_requests.projection){
          out << fits_resids_years[i][j] << "  " << normalised_resids[i][j] << '\n';
        }
      }
      out << "\n";
        }
    }
  } 
  if (pseudofits.size() > 0){
    for (int i=0; i<pseudofits.size(); i++){
      out << "* " << pseudofits_labels[i] << '\n';
      for (int j=1; j<=pseudofits_years[i].size(); j++){
        int year = (int) pseudofits_years[i][j];
        if (year <= quantity_requests.current || quantity_requests.projection){
          out << pseudofits_years[i][j] << "  " << pseudofits[i][j] << '\n';
        }
      }
      out << "\n";
    }
  }
	if (quantity_requests.mark_recapture_X || quantity_requests.mark_recapture_P || quantity_requests.mark_recapture_neg_log_likelihoods){
		for (int i=0; i<mark_recapture_labels.size(); i++){
			out << "* " << mark_recapture_labels[i] << '\n';
			if (quantity_requests.mark_recapture_X){
				out<<".X\n";
				for(int j=1;j<=mark_recapture_X_years[i].size();j++){
					out<<mark_recapture_X_years[i][j]<<'\n';
					out<<mark_recapture_X[i][j-1]<<'\n';
				}
			}
			out<<"\n";
			if (quantity_requests.mark_recapture_P){
				out<<".P\n";
				for(int j=1;j<=mark_recapture_banded_no[i].size();j++){
					out<<mark_recapture_banded_no[i][j]<<"\n";
					for(int k=1;k<=mark_recapture_P_years[i][j-1].size();k++){
						out<<mark_recapture_P_years[i][j-1][k]<<' ';
						out<<mark_recapture_P[i][j-1][k-1]<<'\n';
					}
				}
			}
			out<<"\n";
			if (quantity_requests.mark_recapture_neg_log_likelihoods){
				out<<".neg_log_likelihoods\n";
				for(int j=1;j<=mark_recapture_banded_no[i].size();j++){
					out<<mark_recapture_banded_no[i][j]<<"\n";
					for(int k=1;k<=mark_recapture_neg_log_likelihoods_years[i][j-1].size();k++){
						int year = mark_recapture_neg_log_likelihoods_years[i][j-1][k];
						out<<year<<' ';
						out<<mark_recapture_neg_log_likelihoods[i][j-1][year]<<'\n';
					}
				}
			}
			out<<"\n";

		}
	}
}

Quantity_results::Quantity_results(){
  // Construct the Quantity_results object. Nothing to do so far.
  DEBUG2("Quantity_results::Quantity_results");
  
}


//############################## END OF OPUTPUT.cpp ##############################

