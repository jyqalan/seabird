// const char* time_stamp = "$Date: 2008-09-08 11:17:33 +1200 (Mon, 08 Sep 2008) $\n";
// const char* observations_cpp_id = "$Id: observations.cpp 2229 2008-09-07 23:17:33Z fud $\n";

//############################## OBSERVATIONS ##############################
#include "development.h"
#include "estimation_section.h"
#include "population_section.h"
#include "population_processes.h"
#include "observations.h"


////////////////////////////////////////////////////////////////////////
template<CDVM>
Observations_dataset<DVM>::Observations_dataset(Basic_population_section<DVM>& popn,
                                             Parameter_set<DVM>& e, int pseudo){
  // Construct all the observations, from
  //   -a Population_section 'popn', from which we can get details like the initial and current
  //    years, number of age/size classes, etc.
  //   -a pointer to the ageing-error object (though there may be no ageing error)
  //   -a Parameter_set 'e' containing parameters describing the observations.
  // Apply the overall_variability parameter, if it has been specified.
  // If the last argument is set to 1 (the default is 0), these are pseudo-observations taken from the output parameter file.
  DEBUG0("Observations_dataset::Observations_dataset");
  std::string label;
  for (int i=1; i<=e.get_command_count("abundance"); i++){
    label = e.get_command_labels("abundance")[i-1];
    obs.push_back(new Abundance<DVM>(popn,e,label,0,pseudo));}
  for (int i=1; i<=e.get_command_count("relative_abundance"); i++){
    label = e.get_command_labels("relative_abundance")[i-1];
    obs.push_back(new Relative_abundance<DVM>(popn,e,label,pseudo));}
  for (int i=1; i<=e.get_command_count("bycatches"); i++){
    label = e.get_command_labels("bycatches")[i-1];
    obs.push_back(new Bycatches<DVM>(popn,e,label,pseudo));}
  for (int i=1; i<=e.get_command_count("parameter"); i++){
    label = e.get_command_labels("parameter")[i-1];
    obs.push_back(new Parameter<DVM>(popn,e,label,pseudo));}
  for (int i=1; i<=e.get_command_count("proportions_at"); i++){
    label = e.get_command_labels("proportions_at")[i-1];
    obs.push_back(new Proportions_at<DVM>(popn,e,label,pseudo));}
  for (int i=1; i<=e.get_command_count("mark_recapture"); i++){
    label = e.get_command_labels("mark_recapture")[i-1];
    obs.push_back(new Mark_recapture<DVM>(popn,e,label));}

  std::vector<std::string> all_labels;
  for (int i=0; i<obs.size(); i++){
    label = obs[i]->label;
    all_labels.push_back(label);
    if (in(all_labels[i],".")) fatal(label + " is an invalid name for a time series because it contains a full stop.");
    for (int j=0; j<i; j++){
          if (all_labels[i]==all_labels[j]){
                fatal("You have used the time series label " + all_labels[i] + " for two different time series. Use distinct labels.");
          }
        }
  }
  // set up objective_components
  objective_components.resize(obs.size());
}


template<CDVM>
Observations_dataset<DVM>::~Observations_dataset(){
  DEBUG1("~Observations_dataset");
  for (int i=0; i<obs.size(); i++){
    delete obs[i];}
  
}

template<CDVM>
void Observations_dataset<DVM>::set_request_parameters(Parameter_set<DVM>& p){
  // put entries into the Parameter_set to tell the population section what results to return
  DEBUG0("Observations_dataset::set_request_parameters");
  for (int i=0; i<obs.size(); i++){
    obs[i]->set_request_parameters(p);}

}

template<CDVM>
void Observations_dataset<DVM>::calculate_fits(Basic_population_section<DVM>& popn)
{
  // call after set_request_parameters and running the Population_section
  // (and Qs::get_nuisance_qs, if applicable) to extract the results from popn.results
  // and calculate the fits.
  DEBUG0("Observations_dataset::calculate_fits");  
  for (int i=0; i<obs.size(); i++){
    obs[i]->calculate_fits(popn);}
  
}

template<CDVM>
DOUBLE Observations_dataset<DVM>::get_objective_function(){
  // call after calculate_fits to get the components of the objective function and their sum.
  DEBUG0("Observations_dataset::get_objective_function");
  DOUBLE objective_fn = 0;
  for (int i=0; i<obs.size(); i++){
    objective_components[i] = obs[i]->get_objective_function();
    objective_fn += objective_components[i];
  }
  return objective_fn;
}



template<CDVM>
void Observations_dataset<DVM>::print(ostream& out, int print_fits, int print_resids,
                                                 int print_pearson_resids, int print_normalised_resids){
  DEBUG2("Observations_dataset::print");
  out << "The observations are:";
  for (int i=0; i<obs.size(); i++){
    out << '\n' << obs[i]->label;
  }
  out << "\nFits follow:\n\n";
  for (int i=0; i<obs.size(); i++){
    out << obs[i]->label << " :\n";
    obs[i]->print(out,print_fits,print_resids,print_pearson_resids,print_normalised_resids);
  }  
}

template<CDVM>
void Observations_dataset<DVM>::print_objective_components(ostream& out){
  DEBUG2("Observations_dataset::print_objective_components");
  for (int i=0; i<obs.size(); i++){
    out << obs[i]->label << " : " << objective_components[i] << '\n';}
  out << "\n";  
}




template<CDVM>
Observations<DVM>::~Observations(){
  DEBUG2("~Observations");
  if (obs != 0) delete obs;
  if (fits != 0) delete fits;
  if (objective != 0) delete objective;
  if (years != 0) delete years;
}



template<CDVM>
DOUBLE Observations<DVM>::get_objective_function(){
  DEBUG1("Observations::get_objective_function");
  return this->objective->obj_value(*fits,*(this->obs));
  }

template<CDVM>
MATRIX Observations<DVM>::get_resids(){
  // Calculate the residuals.
  // calculate_fits should have been called first.
  DEBUG1("Observations::get_resids");
  return *(this->obs) - *fits;
}

template<CDVM>
MATRIX Observations<DVM>::get_pearson_resids(){
  // Calculate the Pearson residuals.
  // calculate_fits() should have been called first.
  // works through a call to objective->get_std_devs.
  DEBUG2("Observations::get_standardised_resids()");
  return elem_div(*(this->obs) - *fits,objective->get_std_devs(*(this->obs),*fits));
  // get_std_devs needs to know obs in Coleraine likelihoods (only)

}

template<CDVM>
MATRIX Observations<DVM>::get_normalised_resids(){
  // Calculate the normalised residuals.
  // calculate_fits() should have been called first.
  // works through a call to objective->this->get_normalised_resids,
  // and note the results are undefined unless (objective->normalised_residuals_defined),
  DEBUG2("Observations::get_standardised_resids()");
  return this->objective->get_normalised_resids(*(this->obs),*fits);
}





template<CDVM>
Objective<DVM>* make_objective(Parameter_set<DVM>& e, const std::string& command,
                               const dvector& years, int obs_per_year, std::string& label){
  // Returns a pointer to the objective object.
  // I pulled this out into a separate function because all the time series types use it.
  // Currently there is no check that the objective type is appropriate for the data -
  //   expect errors if you use, for example, a multinomial likelihood for an abundance series.
  DEBUG1("make_objective");
  Objective<DVM>* objective;
  std::string estimator = e.get_string("estimator");
  std::string dist = e.get_string(command+"dist","none");
  if (estimator=="Bayes" || estimator=="likelihood"){
    if (dist=="multinomial-old"){
      objective = new Multinomial_likelihood<DVM>(e,command,years);
    } else if (dist=="multinomial"){
      objective = new Multinomial_withconst_likelihood<DVM>(e,command,years);
    } else if (dist=="Fournier"){
      objective = new Fournier_likelihood<DVM>(e,command,years);
    } else if (dist=="Coleraine"){
      objective = new Coleraine_likelihood<DVM>(e,command,years);
    } else if (dist=="binomial-approx"){
      objective = new Binomial_likelihood<DVM>(e,command,years);
    } else if (dist=="binomial"){
      objective = new Binomial_exact_likelihood<DVM>(e,command,years);
    } else if (dist=="normal"){
      objective = new Normal_likelihood<DVM>(e,command,years);
    } else if (dist=="lognormal"){
      objective = new Lognormal_likelihood<DVM>(e,command,years);
    } else if (dist=="normal-log"){
      objective = new Normal_log_likelihood<DVM>(e,command,years);
    } else if (dist=="normal-by-stdev"){
      objective = new Normal_by_stdev_likelihood<DVM>(e,command,years);
    } else if (dist=="robustified-lognormal"){
      objective = new Robustified_lognormal_likelihood<DVM>(e,command,years);
    } else if (dist=="none"){
      fatal("You have not supplied " + command+"dist");
    } else fatal("Unknown dist " + dist);
  }
  return objective;
}

template<CDVM>
Abundance<DVM>::Abundance(Basic_population_section<DVM>& popn,
                                              Parameter_set<DVM>& e,
                                              const std::string& _label,
                                              int relative, int pseudo){
  // Construct the Abundance observation from the Parameter_set,
  // extracting any other necessary information from the Population_section (e.g. n_areas etc)
  // If relative==1, Abundance::Abundance is being called by Relative_abundance.
  DEBUG1("Abundance::Abundance");
  this->label = _label;
  std::string command = std::string((relative) ? "relative_" : "") + "abundance[" + this->label + "].";
  step = e.get_int(command+"step");
  if (!popn.annual_cycle->valid_step(step)){
          fatal("Bad time step " + itos(step) + " for observation with label " + this->label);}
  this->years = new dvector(e.get_constant_vector(command+"years"));
  selectivity_name = e.get_string(command+"selectivity","none");
  if (selectivity_name != "none" && !popn.annual_cycle->valid_selectivity(selectivity_name)){
          fatal("Bad selectivity " + selectivity_name + " for observation with label " + this->label);}

  proportion_mortality = e.get_constant(command+"proportion_mortality",0.5);
  n_years = this->years->size();
  obs_per_year = 1;
  this->fits = new MATRIX(1,n_years,1,obs_per_year);
  this->obs = new MATRIX(1,n_years,1,obs_per_year);
  if (pseudo){
    this->obs->initialize();
    this->objective = 0;
    if (min(*(this->years)) < popn.annual_cycle->initial || max(*(this->years)) > popn.annual_cycle->final){
      cerr << "years " << *(this->years) << '\n';
      fatal("Invalid years for pseudo-observation " + command);
    }
  } else {
    for (int y=1; y<=this->n_years; y++){
      double year = (*(this->years))[y];
      if (e.get_constant_vector(command+dtos(year)).size() != obs_per_year){
        fatal("Wrong number of observations for year " + dtos(year) + " of " + this->label + ": should be " + itos(obs_per_year));}
      (*(this->obs))[y] = e.get_constant_vector(command+dtos(year));
    }
    if (!relative && e.present(command+"q")){
      fatal("have found " + command + "q - did you mean relative_abundance?");}
    this->objective = make_objective<DVM>(e,command,*(this->years),obs_per_year,this->label);
    if (min(*(this->years)) < popn.annual_cycle->initial || max(*(this->years)) > popn.annual_cycle->current){
      cerr << "years " << *(this->years) << '\n';
      fatal("Invalid years for observation " + command);
    }
  }  
}


template<CDVM>
void Abundance<DVM>::set_request_parameters(Parameter_set<DVM>& p){
  // put entries into the Parameter_set to tell the population section what results to return
  DEBUG1("Abundance::set_request_parameters");
  std::string popn_command = "abundance[" + this->label + "].";
  p.put_constant_vector(popn_command+"years",*(this->years));
  p.put_int(popn_command+"step",step);
  p.put_constant(popn_command+"proportion_mortality",proportion_mortality);
  if (selectivity_name != "none") p.put_string(popn_command+"selectivity",selectivity_name);
}

template<CDVM>
void Abundance<DVM>::calculate_fits(Basic_population_section<DVM>& popn)
{
  // extract the abundances from popn.results
  DEBUG1("Abundance::calculate_fits");
  for (int i=1; i<=this->n_years; i++){
    (*(this->fits))[i][1] = popn.results.abundance[this->label][(int)((*(this->years))[i])];
  }  
}



template<CDVM>
void Abundance<DVM>::print(ostream& out,int print_fits, int print_resids,
                                               int print_pearson_resids, int print_normalised_resids){
  DEBUG2("Abundance::print");
  out << "abundances in time step " << step << ((proportion_mortality!=0.5) ? (" after proportion " + dtos(proportion_mortality) + " of mortality") : "");
  out << ((selectivity_name!="none") ? (" using selectivity " + selectivity_name) : "")<< ":\n";
  out << "year obs     ";
  if (print_fits)   out << "fits    ";
  if (print_resids) out << "resids  ";
  if (print_pearson_resids) out << "Pearson_resids ";
  if (print_normalised_resids && this->objective->normalised_resids_defined()) out << "Normalised_resids ";
  out << '\n';
  out << setprecision(6);
  for (int y=1; y<=this->n_years; y++){
    out << (*(this->years))[y] << " ";
    out << setw(7);
    out << (*(this->obs))[y][1];
    if (print_fits){
      out << ' ';
      out << setw(7);
      out << (*(this->fits))[y][1];
    }
    if (print_resids){
      out << ' ';
      out << setw(7);
      out << this->get_resids()[y][1];
    }
    if (print_pearson_resids){
      out << ' ';
      out << setw(7);
      out << this->get_pearson_resids()[y][1];
    }
    if (print_normalised_resids && this->objective->normalised_resids_defined()){
      out << ' ';
      out << setw(7);
      out << this->get_normalised_resids()[y][1];
    }
    out << '\n';
  }
  out << "objective function: ";
  this->objective->print(out);
  out << '\n';  
 }

template<CDVM>
Relative_abundance<DVM>::Relative_abundance(Basic_population_section<DVM>& popn,
                                                                Parameter_set<DVM>& e,
                                                                const std::string& _label, int pseudo)
  : Abundance<DVM>(popn, e, _label, 1, pseudo){
  // Construct the Relative_abundance observation from the Parameter_set.
  // Most of the work is done by Abundance::Abundance and Qs::Qs, we just need to grab q_name
  // and find out if there is curvature.
  DEBUG1("Relative_abundance::Relative_abundance");
  std::string command = "relative_abundance[" + _label + "].";
  has_curvature = e.get_bool(command+"curvature",0);
  q_name = e.get_string(command+"q");
  q_type = e.get_string("q_type","standard");
  
}



template<CDVM>
void Relative_abundance<DVM>::calculate_fits(Basic_population_section<DVM>& popn)
{
  // extract the abundances from popn.results
  // get the fitted values as per class Abundance,
  // if the series has curvature then get and apply the b from the Qs object,
  // get and apply the q from the Qs object
  DEBUG1("Relative_abundance::calculate_fits");
  Abundance<DVM>::calculate_fits(popn);
  q = qs_ptr->q[q_name];
  VECTOR col_maxs(1,this->obs_per_year);
  if (has_curvature){
    b = qs_ptr->b[q_name];
    if (b>5){fatal("The curvature parameter b is very large (>5)");}
    if(q_type=="scaled") {
      col_maxs = 0;
      for (int y=1; y<=this->n_years; y++){
        for (int j=1; j<=this->obs_per_year; j++){
          col_maxs = fmax(col_maxs[j],(*(this->fits))[y][j]);
        }
      }
      for (int y=1; y<=this->n_years; y++){
        for (int j=1; j<=this->obs_per_year; j++){
          (*(this->fits))[y][j] = pow((*(this->fits))[y][j] / col_maxs[j], 1.0/b);
        }
      }
    } else {
      for (int y=1; y<=this->n_years; y++){
        for (int j=1; j<=this->obs_per_year; j++){
          (*(this->fits))[y][j] = pow((*(this->fits))[y][j], 1.0/b);
        }
      }
    }
  }
  (*(this->fits)) *= q;  
}



template<CDVM>
void Relative_abundance<DVM>::print(ostream& out, int print_fits, int print_resids,
                                                 int print_pearson_resids, int print_normalised_resids){
  DEBUG2("Relative_abundance::print");
  out << "relative ";
  if (print_fits){
    out << "(with q = " << q;
    if (has_curvature) out << ", curvature b = " << b << ", and q_type '" << q_type << "'" ;
    out << ") ";
  } else if (has_curvature) out << "(with curvature) ";
  Abundance<DVM>::print(out,print_fits,print_resids,
                        print_pearson_resids,print_normalised_resids);
  
}

template<CDVM>
Bycatches<DVM>::Bycatches(Basic_population_section<DVM>& popn,
                                              Parameter_set<DVM>& e,
                                              const std::string& _label, int pseudo){
  // Construct the Bycatches observation from the Parameter_set,
  DEBUG1("Bycatches::Bycatches");
  this->label = _label;
  std::string command = "bycatches[" + this->label + "].";
  this->years = new dvector(e.get_constant_vector(command+"years"));
  this->fishery_name = e.get_string(command+"fishery");
  if(!popn.annual_cycle->valid_fishery(this->fishery_name)){
	  fatal("Invalid fishery for obseration "+ command);
  }
  int j = pos(popn.annual_cycle->fishery_names,this->fishery_name);
  this->step = (*popn.annual_cycle->fishery_times)[j];

  n_years = this->years->size();
  obs_per_year = 1;
  this->fits = new MATRIX(1,n_years,1,obs_per_year);
  this->obs = new MATRIX(1,n_years,1,obs_per_year);
  if (pseudo){
    this->obs->initialize();
    this->objective = 0;
    if (min(*(this->years)) < popn.annual_cycle->initial || max(*(this->years)) > popn.annual_cycle->final){
      cerr << "years " << *(this->years) << '\n';
      fatal("Invalid years for pseudo-observation " + command);
    }
  } else {
    for (int y=1; y<=this->n_years; y++){
      double year = (*(this->years))[y];
      if (e.get_constant_vector(command+dtos(year)).size() != obs_per_year){
        fatal("Wrong number of observations for year " + dtos(year) + " of " + this->label + ": should be " + itos(obs_per_year));}
      (*(this->obs))[y] = e.get_constant_vector(command+dtos(year));
    }
    this->objective = make_objective<DVM>(e,command,*(this->years),obs_per_year,this->label);
    if (min(*(this->years)) < popn.annual_cycle->initial || max(*(this->years)) > popn.annual_cycle->current){
      cerr << "years " << *(this->years) << '\n';
      fatal("Invalid years for observation " + command);
    }
  }  
}


template<CDVM>
void Bycatches<DVM>::set_request_parameters(Parameter_set<DVM>& p){
  // put entries into the Parameter_set to tell the population section what results to return
  DEBUG1("Bycatches::set_request_parameters");
  p.put_int("requests.actual_catches",1);
}

template<CDVM>
void Bycatches<DVM>::calculate_fits(Basic_population_section<DVM>& popn)
{
  // extract the abundances from popn.results
  DEBUG1("Bycatches::calculate_fits");
  for (int i=1; i<=this->n_years; i++){
	  (*(this->fits))[i][1] = popn.results.actual_catches[(int)((*(this->years))[i])][this->fishery_name];
  }  
}



template<CDVM>
void Bycatches<DVM>::print(ostream& out,int print_fits, int print_resids,
                                               int print_pearson_resids, int print_normalised_resids){
  DEBUG2("Bycatches::print");
  out << "Bycatches for fishery "+fishery_name<<"in time step " << step<<":\n";
  out << "year obs     ";
  if (print_fits)   out << "fits    ";
  if (print_resids) out << "resids  ";
  if (print_pearson_resids) out << "Pearson_resids ";
  if (print_normalised_resids && this->objective->normalised_resids_defined()) out << "Normalised_resids ";
  out << '\n';
  out << setprecision(6);
  for (int y=1; y<=this->n_years; y++){
    out << (*(this->years))[y] << " ";
    out << setw(7);
    out << (*(this->obs))[y][1];
    if (print_fits){
      out << ' ';
      out << setw(7);
      out << (*(this->fits))[y][1];
    }
    if (print_resids){
      out << ' ';
      out << setw(7);
      out << this->get_resids()[y][1];
    }
    if (print_pearson_resids){
      out << ' ';
      out << setw(7);
      out << this->get_pearson_resids()[y][1];
    }
    if (print_normalised_resids && this->objective->normalised_resids_defined()){
      out << ' ';
      out << setw(7);
      out << this->get_normalised_resids()[y][1];
    }
    out << '\n';
  }
  out << "objective function: ";
  this->objective->print(out);
  out << '\n';  
 }


template<CDVM>
Parameter<DVM>::Parameter(Basic_population_section<DVM>& popn,
                                              Parameter_set<DVM>& e,
                                              const std::string& _label, int pseudo){
  // Construct the Bycatches observation from the Parameter_set,
	DEBUG1("Parameter::Parameter");
	this->label = _label;
	std::string command = "parameter[" + this->label + "].";
	this->parameter_name = e.get_string(command+"parameter_name");

	if (in(popn.state.derived_parameters,this->parameter_name)){
		this->step=popn.state.derived_parameters[this->parameter_name]->step;
	} else { 
		fatal("parameter.parameter_name\n You ask for "+this->parameter_name+",this is not a derived parameter");
	}

	if (e.present(command+"years")){
		this->years = new dvector(e.get_constant_vector(command+"years"));
	} else {
		this->years = new dvector();
		(*this->years)[1] = popn.annual_cycle->initial;
	}

	n_years = this->years->size();
	obs_per_year = 1;
	this->fits = new MATRIX(1,n_years,1,obs_per_year);
	this->obs = new MATRIX(1,n_years,1,obs_per_year);
	if (pseudo){
		this->obs->initialize();
		this->objective = 0;
		if (min(*(this->years)) < popn.annual_cycle->initial || max(*(this->years)) > popn.annual_cycle->final){
			cerr << "years " << *(this->years) << '\n';
			fatal("Invalid years for pseudo-observation " + command);
		}
	} else {
    for (int y=1; y<=this->n_years; y++){
      double year = (*(this->years))[y];
      if (e.get_constant_vector(command+dtos(year)).size() != obs_per_year){
        fatal("Wrong number of observations for year " + dtos(year) + " of " + this->label + ": should be " + itos(obs_per_year));}
      (*(this->obs))[y] = e.get_constant_vector(command+dtos(year));
    }
    this->objective = make_objective<DVM>(e,command,*(this->years),obs_per_year,this->label);
    if (min(*(this->years)) < popn.annual_cycle->initial || max(*(this->years)) > popn.annual_cycle->current){
      cerr << "years " << *(this->years) << '\n';
      fatal("Invalid years for observation " + command);
    }
  }  
}



template<CDVM>
void Parameter<DVM>::calculate_fits(Basic_population_section<DVM>& popn)
{
  // extract the abundances from popn.results
	DEBUG1("Parameter::calculate_fits");
	for (int i=1; i<=this->n_years; i++){
	  (*(this->fits))[i][1] =  (*(popn.state.derived_parameters[this->parameter_name]->values))[(*this->years)[i]];
  }  
}



template<CDVM>
void Parameter<DVM>::print(ostream& out,int print_fits, int print_resids,
                                               int print_pearson_resids, int print_normalised_resids){
  DEBUG2("Parameter::print");
  out << "paramemter observation for derived_parameter "+parameter_name<<"in time step " << step<<":\n";
  out << "year obs     ";
  if (print_fits)   out << "fits    ";
  if (print_resids) out << "resids  ";
  if (print_pearson_resids) out << "Pearson_resids ";
  if (print_normalised_resids && this->objective->normalised_resids_defined()) out << "Normalised_resids ";
  out << '\n';
  out << setprecision(6);
  for (int y=1; y<=this->n_years; y++){
    out << (*(this->years))[y] << " ";
    out << setw(7);
    out << (*(this->obs))[y][1];
    if (print_fits){
      out << ' ';
      out << setw(7);
      out << (*(this->fits))[y][1];
    }
    if (print_resids){
      out << ' ';
      out << setw(7);
      out << this->get_resids()[y][1];
    }
    if (print_pearson_resids){
      out << ' ';
      out << setw(7);
      out << this->get_pearson_resids()[y][1];
    }
    if (print_normalised_resids && this->objective->normalised_resids_defined()){
      out << ' ';
      out << setw(7);
      out << this->get_normalised_resids()[y][1];
    }
    out << '\n';
  }
  out << "objective function: ";
  this->objective->print(out);
  out << '\n';  
 }


template<CDVM>
void Proportions_at<DVM>::set_request_parameters(Parameter_set<DVM>& p){
  // put entries into the Parameter_set to tell the population section what results to return
  // we ask for numbers-at, then Proportions_at::calculate_fits converts them to proportions-at
  // Note that for an age-based model we ask for numbers in all age classes,
  //  which we may need for ageing error.
  DEBUG1("Proportions_at::set_request_parameters");
  std::string popn_command = "numbers_at[" + this->label + "].";
  p.put_constant_vector(popn_command+"years",*(this->years));
  p.put_int(popn_command+"step",step);
  p.put_constant(popn_command+"proportion_mortality",proportion_mortality);
  p.put_constant_vector(popn_command+"class_nums",class_nums);
  p.put_int(popn_command+"plus_group",plus_group);
  if (selectivity_name != "none") p.put_string(popn_command+"ogive",selectivity_name);

}

template<CDVM>
void Proportions_at<DVM>::calculate_fits(Basic_population_section<DVM>& popn){
  // extract the numbers-at from popn.results
  DEBUG1("Proportions_at::calculate_fits");
  int max_class_in_result, col_in_fits;
  VECTOR *result;
  for (int y=1; y<=this->n_years; y++){
    if (!in(popn.results.numbers_at[this->label],(int)((*(this->years))[y]))) continue;
    result = new VECTOR(popn.results.numbers_at[this->label][(int)((*(this->years))[y])]);
    max_class_in_result = result->size();
    for (int i = 1; i<=class_nums.size(); i++){
		int j = (int)class_nums[i]; 
        (*(this->fits))[y][i]  = (*result)[j];
        if (plus_group){
			int end_index = class_nums.size();
            (*(this->fits))[y][end_index] = 0;
			for (int j = (int)class_nums[end_index]; j<=max_class_in_result; j++){
              (*(this->fits))[y][end_index] += (*result)[j];
			}
		}
	}
    delete result;

  }  // end of loop over years

  // convert from numbers to proportions
  DOUBLE denominator;
  for (int y=1; y<=this->n_years; y++){
    if (sum_to_one){
      denominator = sum((*(this->fits))[y]);
    } else {
        denominator = sum(popn.results.numbers_at[this->label][(int)((*(this->years))[y])]);
    }
   
    if(denominator>0) (*(this->fits))[y] /= denominator; // if sum(fits)==0, then don't divide by zero, just return the fits (which should all equal zero)
    // (*(this->fits))[y] /= denominator;
  }
}


template<CDVM>
void Proportions_at<DVM>::print(ostream& out, int print_fits, int print_resids,
                                               int print_pearson_resids, int print_normalised_resids){
  DEBUG2("Proportions_at::print");
  out << "proportions-at-class" << " in time step " << step << ((proportion_mortality!=0.5) ? (" after proportion " + dtos(proportion_mortality) + " of mortality") : "") << ((selectivity_name!="none") ? (" using selectivity " + selectivity_name) : "")  << " (" << (sum_to_one ? "" : "not ") << "constrained to sum to 1):\n";
  print_header(out,"obs");
  for (int y=1; y<=this->n_years; y++){
    out << (*(this->years))[y] << " ";
    for (int i=1; i<=this->obs_per_year; i++){
      out << setw(7) << (*(this->obs))[y][i] << " ";
    }
    out << '\n';
  }
  if (print_fits){
    print_header(out,"fits");
    for (int y=1; y<=this->n_years; y++){
      out << (*(this->years))[y] << " ";
      for (int i=1; i<=this->obs_per_year; i++){
        out << setw(7) << (*(this->fits))[y][i] << " ";
      }
      out << '\n';
    }
  }
  if (print_resids){
    MATRIX resids(this->get_resids());
    print_header(out,"resids");
    for (int y=1; y<=this->n_years; y++){
      out << (*(this->years))[y] << " ";
      for (int i=1; i<=this->obs_per_year; i++){
        out << setw(7) << resids[y][i] << " ";
      }
      out << '\n';
    }
  }
  if (print_pearson_resids){
    MATRIX pearson_resids(this->get_pearson_resids());
    print_header(out,"pearson_resids");
    for (int y=1; y<=this->n_years; y++){
      out << (*(this->years))[y] << " ";
      for (int i=1; i<=this->obs_per_year; i++){
        out << setw(7) << pearson_resids[y][i] << " ";
      }
      out << '\n';
    }
  }
  if (print_normalised_resids && this->objective->normalised_resids_defined()){
    MATRIX normalised_resids(this->get_normalised_resids());
    print_header(out,"normalised_resids");
    for (int y=1; y<=this->n_years; y++){
      out << (*(this->years))[y] << " ";
      for (int i=1; i<=this->obs_per_year; i++){
        out << setw(7) << normalised_resids[y][i] << " ";
      }
      out << '\n';
    }
  }
  out << "objective function: ";
  this->objective->print(out);
  out << '\n';
}

template<CDVM>
void Proportions_at<DVM>::print_header(ostream& out, const std::string& what_it_is){
  // called repeatedly by print()
  DEBUG2("proportions_at::print_header");
  out << setprecision(6);
  out << what_it_is << (plus_group ? " (last class is a plus group)" : "") << ":\nclass ";
  for (int i=1; i<=class_nums.size(); i++){
	out << setw(7) << class_nums[i] << " ";
  }
  out << '\n';
}

template<CDVM>
Proportions_at<DVM>::Proportions_at(Basic_population_section<DVM>& popn,
                                                        Parameter_set<DVM>& e,
                                                        const std::string& _label,
														int pseudo)
  : command("proportions_at[" + _label + "].")
  , class_nums(e.get_constant_vector(command+"class_nums"))
  // Construct the Proportions_at observation from the Parameter_set,
  // extracting any other necessary information from the Population_section 
{
  DEBUG1("Proportions_at::Proportions_at");
  this->label = _label;
  step = e.get_int(command+"step");
  if (!popn.annual_cycle->valid_step(step)){
          fatal("Bad time step " + itos(step) + " for observation with label " + this->label);}
  this->years = new dvector(e.get_constant_vector(command+"years"));
  n_years = this->years->size();
  selectivity_name = e.get_string(command+"ogive","none");
  if (selectivity_name != "none" && !popn.annual_cycle->valid_selectivity(selectivity_name)){
          fatal("Bad selectivity " + selectivity_name + " for observation with label " + this->label);}
  proportion_mortality = e.get_constant(command+"proportion_mortality",0.5);
  plus_group = e.get_bool(command+"plus_group",0);


  for(int i=1; i<=class_nums.size(); i++){
	if( fabs( floor(class_nums[i]) - class_nums[i] ) > 1e-8 )
		fatal("For proportions_at[" + _label + "], entries for class_nums should be integers");
  }
  for(int i=1; i<=class_nums.size()-1; i++){
       if ( class_nums[i+1] <= class_nums[i] )
         fatal("For proportions_at[" + _label + "], entries for class_nums should increase from left to right");
  }
  for(int i=1; i<=class_nums.size(); i++){
		if (!popn.state.valid_index(class_nums[i]))
		fatal("For proportions_at[" + _label + "], entries for class_nums should be a valid partition class");
  }
 

  n_classes = class_nums.size();

  obs_per_year = (int) n_classes;
  this->fits = new MATRIX(1,n_years,1,obs_per_year);
  this->obs = new MATRIX(1,n_years,1,obs_per_year);
  sum_to_one = e.get_bool(command+"sum_to_one",1);
  if (pseudo){
    this->obs->initialize();
    this->objective = 0;
    if (min(*(this->years)) < popn.annual_cycle->initial || max(*(this->years)) > popn.annual_cycle->final){
      cerr << "years " << *(this->years) << '\n';
      fatal("Invalid years for pseudo-observation " + command);
    }
  }
  else {
    for (int y=1; y<=this->n_years; y++){
      double year = (*(this->years))[y];
      if (e.get_constant_vector(command+dtos(year)).size() != obs_per_year){
          fatal("Wrong number of observations for year " + dtos(year) + " of " + this->label + ": should be " +
          itos(obs_per_year) +
          ". You may have omitted or misspecified the class_nums, class_nums_male, class_nums_female arguments.\n");
        }
      (*(this->obs))[y] = e.get_constant_vector(command+dtos(year));
      if (sum_to_one && (sum((*(this->obs))[y])<0.99 || sum((*(this->obs))[y])>1.01)){
        cout << "Observations don't sum to 1 for year " << year << " of proportions-at observation " << this->label << '\n';
       (*(this->obs))[y] /= sum((*(this->obs))[y]);
	  }
	}
    this->objective = make_objective<DVM>(e,command,*(this->years),obs_per_year,this->label);
    if (min(*(this->years)) < popn.annual_cycle->initial || max(*(this->years)) > popn.annual_cycle->current){
      cerr << "years " << *(this->years) << '\n';
      fatal("Invalid years for observation " + command);
    }
  }

}

 template<CDVM>
 Mark_recapture<DVM>::Mark_recapture(Basic_population_section<DVM>& popn,
 	    								Parameter_set<DVM>& e,
     									const std::string& _label)
 : command ("mark_recapture["+_label+"].")
 , banded_no (e.get_constant_vector("mark_recapture["+_label+"].banded_no"))
 , composite_class_indices(e.get_constant_vector("mark_recapture["+_label+"].composite_class_indices",dvector("{-1}")))
{
	DEBUG1("Mark_recapture::Mark_recapture");
	this->label = _label;\
	// set all the stuff below to 0 as we have our own quantities for the calculate objective function
	step = e.get_int(command+"step");
	if (!popn.annual_cycle->valid_step(step)){
		fatal("Bad time step " + itos(step) + " for observation with label " + this->label);
	}
	proportion_mortality = e.get_constant(command+"proportion_mortality",0.5);
	n_banded= banded_no.size();
	if(e.present(command+"composite_class_indices")){
		for (int i= 1; i <= composite_class_indices.size();i++){
			if(composite_class_indices[i]<=popn.state.n_cols){
				fatal("composite_class_indices "+dtos(composite_class_indices[i])+ " for for observation with label " + this->label+":\n"+
					"should be greater than n_classes.");
			}
			dvector indices = e.get_constant_vector(command+"composite_class_"+dtos(composite_class_indices[i]));
			for (int j=1;j<=indices.size();j++){
				if (!in (popn.state.col_indices_names,(int)indices[j])){
					fatal("composite_class_"+dtos(composite_class_indices[i])+ " for for observation with label " + this->label+":\n"+
						"should include integers between 1 and n_classes.");
				}
			}
			composite_classes.insert(make_pair((int)composite_class_indices[i],indices));
		}
	} 

	all_classes = composite_classes;
	dvector non_composite_classes(1,popn.state.n_cols);
	for(int i=1;i<=popn.state.n_cols;i++){
		dvector v(1);
		v[1]=i;
		non_composite_classes[i]=i;
		all_classes.insert(make_pair(i,v));
	}
	all_classes.insert(make_pair(0,non_composite_classes));
	all_classes.insert(make_pair(-1,non_composite_classes));

	std::vector<double> first_years;
	obs_first_year = popn.annual_cycle->current;
	obs_last_year = popn.annual_cycle->initial;

    for (int i=1; i<=this->n_banded; i++){
		double b = (this->banded_no)[i];
		dvector obs_row = e.get_constant_vector(command+"banded_"+dtos(b));
		if (obs_row.size()<3){
			fatal("binded_"+dtos(b)+" for observation with label " + this->label+":\n"+
				"You need to specify at least 3 numbers: the year of binding, the last year of observation, and the observed classes in each year.");
		} 
		if(obs_row[1]<popn.annual_cycle->initial || obs_row[1]>popn.annual_cycle->current){
			fatal("binded_"+dtos(b)+" for observation with label " + this->label+":\n"+
			     "The year of binding for is not between initial and current model year.");
		}
		if(obs_row[2]<popn.annual_cycle->initial || obs_row[2]>popn.annual_cycle->current){
			fatal("binded_"+dtos(b)+" for observation with label " + this->label+":\n"+
			     "The last year of observation for is not between initial and current model year.");
		}
		if(obs_row[1]>=obs_row[2]){
			fatal("binded_"+dtos(b)+" for observation with label " + this->label+":\n"+
				   "The year of binding should be less than  the last year of observation");
		}
		if(obs_row[2]-obs_row[1]+1 != obs_row.size()-2){
			fatal("binded_"+dtos(b)+" for observation with label " + this->label+":\n"+
				  "The number of observed classes is not equal to (the last year of observation) - (the year of binding)+1");
		}
		if (!in(first_years,obs_row[1])){
			first_years.push_back(obs_row[1]);
		}
		dvector obs_classes_b(obs_row[1],obs_row[2]);
		for (int y=obs_row[1];y<=obs_row[2];y++){
			double class_index = obs_row[y-obs_row[1]+3];
			// check observed classes:
			if (in(popn.state.col_indices_names,(int)class_index) || in(composite_classes,(int)class_index) ||(int)class_index ==0 ||(int)class_index ==-1){
				obs_classes_b[y] = class_index;
			} else {
				fatal("binded_"+dtos(b)+" for observation with label " + this->label+":\n"+
							"should be a specific class, a composite class, 0 or -1.");
			}
		}
		obs_classes.insert(make_pair(b,obs_classes_b));
		obs_first_years.insert(make_pair(b,obs_row[1]));
		obs_last_years.insert(make_pair(b,obs_row[2]));
		if(obs_first_year>obs_row[1]){
			obs_first_year = obs_row[1];
		}
		if(obs_last_year<obs_row[2]){
			obs_last_year = obs_row[2];
		}
	}
	// If an observed class of a banded bird is -1, those of other banded should also be -1 for that year
	for (int i=1; i<=n_banded; i++){
		double this_b = banded_no[i];
		for (int y=obs_classes[this_b].indexmin(); y<=obs_classes[this_b].indexmax();y++){
			if(obs_classes[this_b][y]==-1){
				for (int j=1; j<=this->n_banded; j++){
					double other_b = banded_no[j];
					if(this_b != other_b && obs_classes[other_b].indexmin() <= y &&  y <= obs_classes[other_b].indexmax()){
						if(obs_classes[other_b][y] !=-1){
							fatal("binded_"+dtos(this_b)+ " in year "+dtos(y)+" for observation with label " + this->label+":\n"+
							"has an observed class of -1, but binded_"+dtos(other_b)+" has't.");
						} 
					}
				} 
			}  
		} //for
	} //for

	// use this->years to store the years in which birds were marked.
	this->years=new dvector(1,first_years.size());
	for(int i=1;i<=first_years.size();i++){
		(*this->years)[i] = first_years[i-1];
	}
   

	resight_p_name = e.get_string(command+"resight_p","none");
    if (resight_p_name != "none" && !popn.annual_cycle->valid_resight_p(resight_p_name)){
          fatal("Bad resight_p " + resight_p_name + " for observation with label " + this->label);
	}
	// initialise X
	for (int y=obs_first_year;y<=obs_last_year-1;y++){
		MATRIX X_by_year(1,popn.state.n_cols,1,popn.state.n_cols);
		X.insert(make_pair(y,X_by_year));
	}
	// initialise P
	for(int l=1;l<=n_banded;l++){
		int b=banded_no[l];
		std::map<int,VECTOR> P_by_b;
		for(int y=obs_first_years[b];y<=obs_last_years[b]-1;y++){
			P_by_b.insert(make_pair(y,VECTOR(1,popn.state.n_cols)));
		}
		P.insert(make_pair(b,P_by_b));
	}

	optimiser=e.get_bool(command+"optimiser",0);
	if(optimiser){
		for (int i=1; i<=this->n_banded; i++){
			double b = (this->banded_no)[i];
			double similar_b=e.get_constant_vector("mark_recapture_optimiser["+_label+"].banded_"+dtos(b))[1];
			double similar_year=e.get_constant_vector("mark_recapture_optimiser["+_label+"].banded_"+dtos(b))[2];
			//We assume similar_b and similar_year are all right,no check done
			similar_binded_no.insert(make_pair(b,similar_b));
			similar_binded_year.insert(make_pair(b,similar_year));
		}
	}


	

	this->obs=0;
	this->fits = 0 ;
	this->objective = 0;

}

template<CDVM>
void Mark_recapture<DVM>::set_request_parameters(Parameter_set<DVM>& p){
  // put entries into the Parameter_set to tell the population section what results to return
  DEBUG1("Mark_recapture::set_request_parameters");
  std::string popn_command = "numbers_at[" + this->label + "].";
  p.put_constant_vector(popn_command+"years",*(this->years));
  p.put_int(popn_command+"step",step);
  p.put_constant(popn_command+"proportion_mortality",proportion_mortality);
  p.put_int("requests.total_survival_at_class",1);

}

template<CDVM>
DOUBLE multi_T_by_step(std::map<int,std::map<int,VECTOR> >& T,int y,int _class,int start_step,int end_step){
	//accumulate (*) T between start_step and end_step (inclusive)
	DOUBLE result = 1;
	for (int step=start_step;step<=end_step;step++){
		result=result*T[y][step][_class];
	}
	return result;
}


template<CDVM>
void Mark_recapture<DVM>::calculate_fits(Basic_population_section<DVM>& popn)
{
  // extract the abundances from popn.results
	DEBUG1("Mark_recapture::calculate_fits");
	// Initiaise the neg_log_likelihoods structure
    neg_log_likelihoods = std::map<int,VECTOR>();
	std::map<int,VECTOR> n = popn.results.numbers_at[this->label];
	std::map<int,std::map<int,VECTOR> > T = popn.results.total_survival_at_class;
	std::map<int,std::map<int,VECTOR> > Tp = T;
	for(int y=popn.annual_cycle->initial; y<=popn.annual_cycle->current; y++){
		for(int step=1; step<=popn.annual_cycle->time_steps; step++){
			for(int _class=1;_class<=popn.state.n_cols;_class++){
				Tp[y][step][_class] = 1-proportion_mortality+proportion_mortality*T[y][step][_class];
			}
		}
	}
	MATRIX	r(obs_first_year,obs_last_year,1,popn.state.n_cols); 
	if (resight_p_name == "none"){
		r=1;
	} else {
		Resight_p<DVM>* resight_p = popn.annual_cycle->resight_ps[resight_p_name];
		for (int y=obs_first_year;y<=obs_last_year;y++){
			r[y]  = resight_p->get_resight_p_at_class(popn.state,y,step);
			for(int i=1;i<=popn.state.n_cols;i++){
				if(r[y][i]<0 || r[y][i]>1){
					fatal("year "+itos(y)+" step "+itos(step)+" resight_p "+resight_p_name+" at class "+itos(i)+" is out of[0,1]");
				}
			}
		}
	}
	std::map<int,MATRIX> t;
	for (int y=obs_first_year;y<=obs_last_year;y++){
		t.insert(make_pair(y,popn.annual_cycle->transition->get_transition_at_class(popn.state,y)));
	}
	for (int y=obs_first_year;y<=obs_last_year-1;y++){
		for(int i=1;i<=popn.state.n_cols;i++){
			for(int j=1;j<=popn.state.n_cols;j++){
				if(this->step > popn.annual_cycle->transition->step){
					DOUBLE T_iy=multi_T_by_step<DVM>(T,y,i,this->step+1,popn.annual_cycle->time_steps);
					DOUBLE T_iyplus=multi_T_by_step<DVM>(T,y+1,i,1,popn.annual_cycle->transition->step);
					DOUBLE T_jyplus=multi_T_by_step<DVM>(T,y+1,j,popn.annual_cycle->transition->step+1,this->step-1);
					if(t[y+1][i][j]!=0)
						X[y][i][j] = T[y][step][i]/Tp[y][step][i]*(T_iy)*(T_iyplus)*(T_jyplus)*(Tp[y+1][step][j])*t[y+1][i][j];
					else
						X[y][i][j] =0;
				} else {
					DOUBLE T_iy=multi_T_by_step<DVM>(T,y,i,this->step+1,popn.annual_cycle->transition->step);
					DOUBLE T_jy=multi_T_by_step<DVM>(T,y,j,popn.annual_cycle->transition->step+1,popn.annual_cycle->time_steps);
					DOUBLE T_jyplus=multi_T_by_step<DVM>(T,y+1,j,1,this->step-1);
					if(t[y+1][i][j]!=0)
						X[y][i][j] = T[y][step][i]/Tp[y][step][i]*(T_iy)*(T_jy)*(T_jyplus)*(Tp[y+1][step][j])*t[y][i][j];
					else
						X[y][i][j] =0;
				}
			}
		}
	}
	
	std::map<int,MATRIX >	X_r,X_one_minus_r; 
	for(int y=obs_first_year+1;y<=obs_last_year;y++){
		MATRIX	X_r_by_year(1,popn.state.n_cols,1,popn.state.n_cols);
		MATRIX	X_one_minus_r_by_year(1,popn.state.n_cols,1,popn.state.n_cols);
		for(int i=1;i<=popn.state.n_cols;i++){
			for(int j=1;j<=popn.state.n_cols;j++){
				X_r_by_year[i][j]=X[y-1][i][j]*r[y][j];
				X_one_minus_r_by_year[i][j]=X[y-1][i][j]*(1-r[y][j]);
			}
		}
		X_r.insert(make_pair(y,X_r_by_year));
		X_one_minus_r.insert(make_pair(y,X_one_minus_r_by_year));
	}


	std::map<int,MATRIX >	xr;	//xr[o][y][i]: o1 in all_classes,o2 in all_classes except -1; obs_first_year+1<=y<=obs_last_years;
	for(std::map<int,dvector>::iterator iter=all_classes.begin();iter!=all_classes.end();iter++){
		int o = iter->first;
		if(o!=-1){
			dvector O = iter->second;
			MATRIX xr_over(obs_first_year+1,obs_last_year,1,popn.state.n_cols);
			for(int y=obs_first_year+1;y<=obs_last_year;y++){
				for(int i=1;i<=popn.state.n_cols;i++){
					xr_over[y][i]=0;
					for(int j=1;j<=O.size();j++){
						//xr_over[y][i]+=X[y-1][i][O[j]]*r[y][O[j]];
						xr_over[y][i]+=X_r[y][i][O[j]];
					}
				}
			}
			xr.insert(make_pair(o,xr_over));
		}
	}
	std::map<int,std::map<int,VECTOR> > nr;//nr[o][y][j]: in composite_classes; obs_first_year<=y<=obs_last_years-1;
	for(std::map<int,dvector>::iterator iter=composite_classes.begin();iter!=composite_classes.end();iter++){
		int o = iter->first;
		dvector O = iter->second;
		std::map<int,VECTOR> nr_by_year;
		for(int y=1;y<=this->years->size();y++){
			int year=(*this->years)[y];
			VECTOR nr_over(1,popn.state.n_cols);
			for(int i=1;i<=popn.state.n_cols;i++){
				nr_over[i]=0;
				for(int j=1;j<=O.size();j++){
					nr_over[i]+=n[year][O[j]]*r[year][O[j]];
				}
				nr_over[i]=n[year][i]*r[year][i]/zerofun(nr_over[i],DELTA);
			}
			nr_by_year.insert(make_pair(year,nr_over));
		}
		nr.insert(make_pair(o,nr_by_year));
	}
	//Calculate P
	for(int l=1;l<=n_banded;l++){
		int b=banded_no[l];
		for(int y=obs_first_years[b];y<=obs_last_years[b]-1;y++){
			if(optimiser){
				if(similar_binded_no[b]!=b && y< similar_binded_year[b]){
					for(int i=1;i<=popn.state.n_cols;i++){
						P[b][y][i]=P[similar_binded_no[b]][y][i];
					}
					continue;
				}
			}
			// Put some calculations here to increase speed
			DOUBLE p_sum_xr=0;
			if((obs_classes[b][y] <1 || obs_classes[b][y] > popn.state.n_cols)){
				if(y>obs_first_years[b] && obs_classes[b][y]!=-1){
					for(int j=1;j<=all_classes[obs_classes[b][y-1]].size();j++){
						int o= all_classes[obs_classes[b][y-1]][j];
						p_sum_xr+=P[b][y-1][o]*xr[obs_classes[b][y]][y][o];
					}
				}
			}
			for(int i=1;i<=popn.state.n_cols;i++){
				// If the bird is observed in a non-composite class
				if(obs_classes[b][y] >=1 && obs_classes[b][y] <=popn.state.n_cols){
					P[b][y][i]= (i==obs_classes[b][y]);
				} else { // If the bird is observed in a composite class
					// in banding year:
					if(y==obs_first_years[b]){
						if( in(composite_classes[obs_classes[b][y]],i)){
							P[b][y][i] = nr[obs_classes[b][y]][y][i];
						} else {
							P[b][y][i] = 0;
						}
					} else { // in  observing years
						if( obs_classes[b][y]>0 && in(composite_classes[obs_classes[b][y]],i)){
							DOUBLE pxr=0;
							for(int j=1;j<=all_classes[obs_classes[b][y-1]].size();j++){
								int o= all_classes[obs_classes[b][y-1]][j];
								//pxr+=P[b][y-1][o]*X[y-1][o][i]*r[y][i];
								pxr+=P[b][y-1][o]*X_r[y][o][i];
							}
							P[b][y][i]=pxr/zerofun(p_sum_xr,DELTA);
						} else if ( obs_classes[b][y]>0 && !in(composite_classes[obs_classes[b][y]],i)){
							P[b][y][i] = 0;
						} else if(obs_classes[b][y]== 0){
							DOUBLE px_one_minus_r=0;
							for(int j=1;j<=all_classes[obs_classes[b][y-1]].size();j++){
								int o= all_classes[obs_classes[b][y-1]][j];
								//px_one_minus_r+=P[b][y-1][o]*X[y-1][o][i]*(1-r[y][i]);
								px_one_minus_r+=P[b][y-1][o]*X_one_minus_r[y][o][i];
							}
							P[b][y][i]= px_one_minus_r/zerofun(1-p_sum_xr,DELTA);
						} else if(obs_classes[b][y]== -1){
							DOUBLE px=0;
							for(int j=1;j<=all_classes[obs_classes[b][y-1]].size();j++){
								int o= all_classes[obs_classes[b][y-1]][j];
								px+=P[b][y-1][o]*X[y-1][o][i];
							}
							P[b][y][i]= px;
						} else  fatal(" Observed class for banded bird "+dtos(b)+ " in year "+dtos(y)+" is not a (non)composite class, or 0, or -1!"); 
					}	//	in observing years
				} // If the bird is observed in a composite class
			}
		}
	}
	// calculate likelihood	
	for(int l=1;l<=n_banded;l++){
		int b=banded_no[l];
		VECTOR neg_log_likelihoods_by_year(obs_first_years[b]+1,obs_last_years[b]);
		for(int y=obs_first_years[b]+1;y<=obs_last_years[b];y++){
			if(optimiser){
				if(similar_binded_no[b]!=b && y<= similar_binded_year[b]){
					neg_log_likelihoods_by_year[y]=neg_log_likelihoods[similar_binded_no[b]][y];
					continue;
				}
			}
			if(obs_classes[b][y]>0){
				DOUBLE p=0;
				for(int i=1;i<=all_classes[obs_classes[b][y-1]].size();i++){
					int o= all_classes[obs_classes[b][y-1]][i];
					p+=P[b][y-1][o]*xr[obs_classes[b][y]][y][o];
				}
				neg_log_likelihoods_by_year[y]=-log(zerofun(p,DELTA));
			} else if (obs_classes[b][y]==0){
				DOUBLE p=0;
				for(int i=1;i<=all_classes[obs_classes[b][y-1]].size();i++){
					int o= all_classes[obs_classes[b][y-1]][i];
					p+=P[b][y-1][o]*(1-xr[obs_classes[b][y]][y][o]);
				}
				p+=1-sum(P[b][y-1]);
				neg_log_likelihoods_by_year[y]=-log(zerofun(p,DELTA));
			} else if ( obs_classes[b][y]==-1){
				neg_log_likelihoods_by_year[y]=0;
			} else fatal(" Observed class for banded bird "+dtos(b)+ " in year "+dtos(y)+" is not a (non)composite class, or 0, or -1!"); 
		}
		neg_log_likelihoods.insert(make_pair(b,neg_log_likelihoods_by_year));
	}
	

	/*
	for(int l=1;l<=n_banded;l++){
		int b=banded_no[l];
		for(int y=obs_first_years[b];y<=obs_last_years[b]-1;y++){
			// Put some calculations here to increase speed
			DOUBLE nr = 0;
			DOUBLE p_sum_xr_1=0;
			DOUBLE p_sum_xr_2=0;
			if((obs_classes[b][y] <1 || obs_classes[b][y] > popn.state.n_cols)){
				if(y==obs_first_years[b]){	
					if(composite_classes.find(obs_classes[b][y])!=composite_classes.end()){
						for (int j=1;j<=composite_classes[obs_classes[b][y]].size();j++){
							int o= composite_classes[obs_classes[b][y]][j];
							nr += n[y][o]*r[y][o];
						}
					}
				}
				if(y>obs_first_years[b]){
					if(composite_classes.find(obs_classes[b][y])!=composite_classes.end()){
						for(int j=1;j<=all_classes[obs_classes[b][y-1]].size();j++){
							int o= all_classes[obs_classes[b][y-1]][j];
							DOUBLE xr=0;
							for(int j_prime=1;j_prime<=composite_classes[obs_classes[b][y]].size();j_prime++){
								int o_prime= composite_classes[obs_classes[b][y]][j_prime];
								xr+=X[y-1][o][o_prime]*r[y][o_prime];
							}
							p_sum_xr_1+=P[b][y-1][o]*xr;
						}
					}
										
					for(int j=1;j<=all_classes[obs_classes[b][y-1]].size();j++){
						int o= all_classes[obs_classes[b][y-1]][j];
						DOUBLE xr=0;
						for(int j_prime=1;j_prime<=X[y-1][o].size();j_prime++){
							xr+=X[y-1][o][j_prime]*r[y][j_prime];
						}
						p_sum_xr_2+=P[b][y-1][o]*xr;
					}
				}
			}
			for(int i=1;i<=popn.state.n_cols;i++){
				// If the bird is observed in a non-composite class
				if(obs_classes[b][y] >=1 && obs_classes[b][y] <=popn.state.n_cols){
					P[b][y][i]= (i==obs_classes[b][y]);
				} else { // If the bird is observed in a composite class
					// in banding year:
					if(y==obs_first_years[b]){
						if( in(composite_classes[obs_classes[b][y]],i)){
							P[b][y][i] = n[y][i]*r[y][i]/zerofun(nr,DELTA);
						} else {
							P[b][y][i] = 0;
						}
					} else { // in  observing years
						if( obs_classes[b][y]>0 && in(composite_classes[obs_classes[b][y]],i)){
							DOUBLE pxr=0;
							for(int j=1;j<=all_classes[obs_classes[b][y-1]].size();j++){
								int o= all_classes[obs_classes[b][y-1]][j];
								pxr+=P[b][y-1][o]*X[y-1][o][i]*r[y][i];
							}
							P[b][y][i]=pxr/zerofun(p_sum_xr_1,DELTA);
						} else if ( obs_classes[b][y]>0 && !in(composite_classes[obs_classes[b][y]],i)){
							P[b][y][i] = 0;
						} else if(obs_classes[b][y]== 0){
							DOUBLE px_one_minus_r=0;
							for(int j=1;j<=all_classes[obs_classes[b][y-1]].size();j++){
								int o= all_classes[obs_classes[b][y-1]][j];
								px_one_minus_r+=P[b][y-1][o]*X[y-1][o][i]*(1-r[y][i]);
							}
							P[b][y][i]= px_one_minus_r/zerofun(1-p_sum_xr_2,DELTA);
						} else if(obs_classes[b][y]== -1){
							DOUBLE px=0;
							for(int j=1;j<=all_classes[obs_classes[b][y-1]].size();j++){
								int o= all_classes[obs_classes[b][y-1]][j];
								px+=P[b][y-1][o]*X[y-1][o][i];
							}
							P[b][y][i]= px;
						} else  fatal(" Observed class for banded bird "+dtos(b)+ " in year "+dtos(y)+" is not a (non)composite class, or 0, or -1!"); 
					}	//	in observing years
				} // If the bird is observed in a composite class
			}
		}
	}
	
	// calculate likelihood	
	for(int l=1;l<=n_banded;l++){
		int b=banded_no[l];
		VECTOR neg_log_likelihoods_by_year(obs_first_years[b]+1,obs_last_years[b]);
		
		for(int y=obs_first_years[b]+1;y<=obs_last_years[b];y++){
			if(obs_classes[b][y]>0){
				DOUBLE p=0;
				for(int i=1;i<=all_classes[obs_classes[b][y-1]].size();i++){
					int o= all_classes[obs_classes[b][y-1]][i];
					DOUBLE xr=0;
				    for(int j=1;j<=all_classes[obs_classes[b][y]].size();j++){
						int o_prime= all_classes[obs_classes[b][y]][j];
						xr+=X[y-1][o][o_prime]*r[y][o_prime];
					}
					p+=P[b][y-1][o]*xr;
				}
				neg_log_likelihoods_by_year[y]=-log(zerofun(p,DELTA));
			} else if (obs_classes[b][y]==0){
				DOUBLE p=0;
				for(int i=1;i<=all_classes[obs_classes[b][y-1]].size();i++){
					int o= all_classes[obs_classes[b][y-1]][i];
					DOUBLE xr=0;
				    for(int j=1;j<=X[y-1][o].size();j++){
						xr+=X[y-1][o][j]*r[y][j];
					}
					p+=P[b][y-1][o]*(1-xr);
				}
				p+=1-sum(P[b][y-1]);
				neg_log_likelihoods_by_year[y]=-log(zerofun(p,DELTA));
			} else if ( obs_classes[b][y]==-1){
				neg_log_likelihoods_by_year[y]=0;
			} else fatal(" Observed class for banded bird "+dtos(b)+ " in year "+dtos(y)+" is not a (non)composite class, or 0, or -1!"); 
		}
		
		neg_log_likelihoods.insert(make_pair(b,neg_log_likelihoods_by_year));
	}
	*/
}



template<CDVM>
void Mark_recapture<DVM>::print(ostream& out,int print_fits, int print_resids,
                                               int print_pearson_resids, int print_normalised_resids){
	DEBUG2("Mark_recapture::print");
	out << "mark_recapture in time step " << step << ((proportion_mortality!=0.5) ? (" after proportion " + dtos(proportion_mortality) + " of mortality") : "");
	if (print_fits){
		//out << "(with resigting probability at classes :\n ";
		//out << ") ";
	}
    out <<'\n';
	out << "bind_no  from  to  classes\n";
	for (int i=1; i<=n_banded; i++){
		int b = banded_no[i];
		out << setw(7);
		out << b <<" ";
		out << setw(7);
		out << obs_classes[b].indexmin()<<" ";
		out << setw(7);
		out << obs_classes[b].indexmax()<<" ";
		for (int i= obs_classes[b].indexmin(); i<=obs_classes[b].indexmax();i++){
			out<<' ';
			out << setw(7);
			out << obs_classes[b][i];
		}
		out<<'\n';
	  }
	out <<'\n';
} 

template<CDVM>
DOUBLE Mark_recapture<DVM>::get_objective_function(){
	DEBUG1("Mark_recapture::get_objective_function");
	DOUBLE results=0;
	for(int l=1;l<=n_banded;l++){
		int b=banded_no[l];
		results+=sum(neg_log_likelihoods[b]);
	}
	return results;
}


template<CDVM>
MATRIX Mark_recapture<DVM>::get_resids(){
        // do nothing - residuals not defined
        DEBUG2("Mark_recapture::get_resids");
        return MATRIX(1,1);
}

template<CDVM>
MATRIX Mark_recapture<DVM>::get_pearson_resids(){
        // do nothing - residuals not defined
        DEBUG2("Mark_recapture::get_pearson_resids");
        return MATRIX(1,1);
}

template<CDVM>
MATRIX Mark_recapture<DVM>::get_normalised_resids(){
        // do nothing - residuals not defined
        DEBUG2("Mark_recapture::get_normalised_resids");
        return MATRIX(1,1);
}
template<CDVM>
dvector Mark_recapture<DVM>::get_mark_recapture_banded_no(){
	DEBUG2("Mark_recapture::get_mark_recapture_binded_no");
	return banded_no;
}

template<CDVM>
std::vector<MATRIX> Mark_recapture<DVM>::get_mark_recapture_X(){
	DEBUG2("Mark_recapture::get_mark_recapture_X");
	std::vector<MATRIX> X;
	for(int y=obs_first_year;y<=obs_last_year-1;y++){
		X.push_back(this->X[y]);
	}
	return X;
}
template<CDVM>
 std::vector<std::vector<VECTOR> > Mark_recapture<DVM>::get_mark_recapture_P(){
	DEBUG2("Mark_recapture::get_mark_recapture_P");
	std::vector<std::vector<VECTOR> > P;
	for (int i=1; i<=n_banded; i++){
		int b = banded_no[i];
		std::vector<VECTOR> P_b;
		for(int y=obs_first_years[b]; y<=obs_last_years[b]-1;y++){
			P_b.push_back(this->P[b][y]);
		}
		P.push_back(P_b);
	}
	return P;
}

template<CDVM>
std::vector<VECTOR> Mark_recapture<DVM>::get_mark_recapture_neg_log_likelihoods(){
	DEBUG2("Mark_recapture::get_mark_recapture_neg_log_likelihoods");
	std::vector<VECTOR> neg_log_likelihoods;
	for (int i=1; i<=n_banded; i++){
		int b = banded_no[i];
		neg_log_likelihoods.push_back(this->neg_log_likelihoods[b]);
	}
	return neg_log_likelihoods;
}
template<CDVM> 
dvector Mark_recapture<DVM>::get_mark_recapture_X_years(){
	DEBUG2("Mark_recapture::get_mark_recapture_X_years");
	dvector years(1,obs_last_year-obs_first_year);
	//obs_first_year <= y <=obs_last_year-1
	for (int i=1;i<=obs_last_year-obs_first_year;i++){
		years[i]=obs_first_year+i-1;
	}
	return years;
}

template<CDVM> 
 std::vector<dvector> Mark_recapture<DVM>::get_mark_recapture_P_years(){
	DEBUG2("Mark_recapture::get_mark_recapture_P_years");
	std::vector<dvector> years;
	for (int i=1; i<=n_banded; i++){
		int b = banded_no[i];
		int first_year_b = obs_first_years[b];
		int last_year_b = obs_last_years[b];
		dvector years_b(1,last_year_b-first_year_b);
		for (int i=1;i<=last_year_b-first_year_b;i++){
			years_b[i]=first_year_b+i-1;
		}
		years.push_back(years_b);
	}
	return years;
}

 template<CDVM> 
 std::vector<dvector> Mark_recapture<DVM>::get_mark_recapture_neg_log_likelihoods_years(){
	DEBUG2("Mark_recapture::get_mark_recapture_neg_log_likelihoods");
	std::vector<dvector> years;
	for (int i=1; i<=n_banded; i++){
		int b = banded_no[i];
		int first_year_b = obs_first_years[b];
		int last_year_b = obs_last_years[b];
		dvector years_b(1,last_year_b-first_year_b);
		for (int i=1;i<=last_year_b-first_year_b;i++){
			years_b[i]=first_year_b+i;
		}
		years.push_back(years_b);
	}
	return years;
}
//############################## END OF OBSERVATIONS.cpp ##############################

// Create particular instantiations of the template

template class Observations_dataset<double, dvector, dmatrix>;
template class Observations_dataset<dvariable, dvv, dvm>;
//template dvariable multi_T_by_step(std::map<int,std::map<int,dvv>>,int,int,int,int);
//template double multi_T_by_step(std::map<int,std::map<int,dvector>>,int,int,int,int);
