// const char* time_stamp = "$Date: 2008-09-08 11:17:33 +1200 (Mon, 08 Sep 2008) $\n";
// const char* population_processes_cpp_id = "$Id: population_processes.cpp 2229 2008-09-07 23:17:33Z fud $\n";

//############################## RECRUITMENT ##############################
#include "development.h"
#include "population_section.h"
#include "population_processes.h"
#include "parser.h"
//////////////////////////////////////////////////////////////////////////



template<CDVM>
void Lognormal_randomiser<DVM>::apply(VECTOR& v, int first_random_index, long seed){
  // replace the elements of v to be randomised by (possibly autocorrelated)
  // standard normal random variables
  DEBUG1("Lognormal_randomiser::apply");
  
  if (first_random_index > v.indexmax()){
    fatal(this->command+"\n No years to randomise in Lognormal_randomiser::apply. Have you set the 'final' or 'first_random_year' parameters correctly?");}
  dvector rands(first_random_index, v.indexmax());
  rands.fill_randn(seed);
  if (first_random_index == v.indexmin() || rho==0){
    v[first_random_index] = rands[first_random_index];
  } else {
    if (sigma_r == 0){
      fatal(this->command+"\n last nonrandom year has implausible value: try increasing sigma_r or making rho=0 or moving to the 'none' randomisation method");}
    if (fabs((log(v[first_random_index - 1]) - mean_on_log_scale) / sigma_r) > 5){
      fatal(this->command+"\n last nonrandom year has implausible value: try increasing sigma_r or making rho=0 or moving to the 'none' randomisation method");}
    DOUBLE previous_index = (log(v[first_random_index - 1]) - mean_on_log_scale) / sigma_r;
    v[first_random_index] = rho * previous_index + sqrt(1-rho*rho) * rands[first_random_index];
  }
  for (int i=first_random_index+1; i<=v.indexmax(); i++){
    v[i] = rho * v[i-1] + sqrt(1-rho*rho) * rands[i];
  }
  // convert the standard normal deviates back into YCS or T's
  for (int i=first_random_index; i<=v.indexmax(); i++){
    v[i] = exp(v[i]*sigma_r + mean_on_log_scale);
  }
  
};

template<CDVM>
Lognormal_randomiser<DVM>::Lognormal_randomiser(Parameter_set<DVM>& p, 
												const std::string& command,
												const std::string& what_it_is){
  // Construct the randomiser from the Parameter_set (from which get sigma_r and rho)
  //   and the first year to be randomised.
  DEBUG1("Lognormal_randomiser::Lognormal_randomiser");
  this->command = command;
  sigma_r = p.get_constant(command + "sigma_r");
  rho = p.get_constant(command + "rho",0);
  mean_on_linear_scale = p.get_constant(command + "mean");
  mean_on_log_scale = log(mean_on_linear_scale) - sigma_r*sigma_r*0.5;
 
};

template<CDVM>
void Lognormal_randomiser<DVM>::print(ostream& out){
  DEBUG2("Lognormal_randomiser::print");
  out << "Lognormal_randomiser for "<<this->command<<"\n"; 
  out << "lognormal with mean of " << mean_on_linear_scale;
  out << ", standard deviation on the log-scale of " << sigma_r;
  if (rho != 0) out << " and autocorrelation on the log-scale of " << rho;
};

template<CDVM>
void Normal_randomiser<DVM>::apply(VECTOR& v, int first_random_index, long seed){
  // replace the elements of v to be randomised by (possibly autocorrelated)
  // standard normal random variables
  DEBUG1("Lognormal_randomiser::apply");
  
  if (first_random_index > v.indexmax()){
    fatal(this->command+"\n No years to randomise in Normal_randomiser::apply. Have you set the 'final' or 'first_random_year' parameters correctly?");}
  dvector rands(first_random_index, v.indexmax());
  rands.fill_randn(seed);
  if (first_random_index == v.indexmin() || rho==0){
    v[first_random_index] = rands[first_random_index];
  } else {
    if (sigma_r == 0){
      fatal(this->command+"\n last nonrandom year has implausible value: try increasing sigma_r or making rho=0 or moving to the 'none' randomisation method");}
    if (fabs((v[first_random_index - 1] - mean) / sigma_r) > 5){
      fatal(this->command+"\n last nonrandom year has implausible value: try increasing sigma_r or making rho=0 or moving to the 'none' randomisation method");}
    DOUBLE previous_index = (v[first_random_index - 1] - mean) / sigma_r;
    v[first_random_index] = rho * previous_index + sqrt(1-rho*rho) * rands[first_random_index];
  }
  for (int i=first_random_index+1; i<=v.indexmax(); i++){
    v[i] = rho * v[i-1] + sqrt(1-rho*rho) * rands[i];
  }
  // convert the standard normal deviates back into YCS or T's
  for (int i=first_random_index; i<=v.indexmax(); i++){
    v[i] = v[i]*sigma_r + mean;
  }
  
};

template<CDVM>
Normal_randomiser<DVM>::Normal_randomiser(Parameter_set<DVM>& p, 
												const std::string& command,
												const std::string& what_it_is){
  // Construct the randomiser from the Parameter_set (from which get sigma_r and rho)
  //   and the first year to be randomised.
  DEBUG1("Normal_randomiser::Normal_randomiser");
  this->command = command;
  sigma_r = p.get_constant(command + "sigma_r");
  rho = p.get_constant(command + "rho",0);
  mean = p.get_constant(command + "mean");
};

template<CDVM>
void Normal_randomiser<DVM>::print(ostream& out){
  DEBUG2("Normal_randomiser::print");
  out << "Normal_randomiser for "<<this->command<<"\n"; 
  out << "Normal_randomiser with mean of " << mean;
  out << ", standard deviation of " << sigma_r;
  if (rho != 0) out << " and autocorrelation of " << rho;
};




template<CDVM>
Empirical_randomiser<DVM>::Empirical_randomiser(Parameter_set<DVM>& p,
											  const std::string& command,
                                              const std::string& what_it_is,
                                              const VECTOR& original_values,
											  const dvector index_range):index_range(index_range){
  // Construct the randomiser from the original values,
  //   the Parameter_set (from which get the range of years to be resampled from)
  //   and the first year to be randomised.
  DEBUG1("Empirical_randomiser::Empirical_randomiser");
  this->command = command;
  resample_from = new dvector(1,(int)index_range[2]-(int)index_range[1]+1);
  
  for (int i=(int)index_range[1]; i<=(int)index_range[2]; i++){
    (*resample_from)[i-index_range[1]+1] = value(original_values[i]);
	
  }
};

template<CDVM>
void Empirical_randomiser<DVM>::set(const VECTOR& values){
  // Rest the randomiser from the values,
   DEBUG1("Empirical_randomiser::set");
  for (int i=(int)index_range[1]; i<=(int)index_range[2]; i++){
    (*resample_from)[i-index_range[1]+1] = value(values[i]);
  }
}

template<CDVM>
void Empirical_randomiser<DVM>::apply(VECTOR& v, int first_random_index, long seed){
  // Sampling with replacement
  DEBUG1("Empirical_randomiser::apply");
  if (first_random_index > v.indexmax()){
    fatal(this->command+"\n No years to randomise in Empirical_randomiser::apply. Have you set the 'final' parameter correctly?");}
  dvector rands(first_random_index,v.indexmax());
  // Generate random indices from 1 to (resample_from->size())
  // but that could produce indices of 0, with very small prob... check for these later
  rands.fill_randu(seed);
  rands = ceil(rands * resample_from->size());
  for (int i=first_random_index; i<=v.indexmax(); i++){
    v[i] = (*resample_from)[fmax(rands[i],1)];
  }
};

template<CDVM>
void Empirical_randomiser<DVM>::print(ostream& out){
  DEBUG2("Empirical_randomiser::print");
  out << "Empirical_randomiser for "<<this->command<<"\n"; 
  out << "resample from these values";
  out << (*resample_from);
};


template<CDVM>
Empirical_randomiser<DVM>::~Empirical_randomiser(){
  DEBUG2("~Empirical_randomiser()");
  delete resample_from;
}


template<CDVM>
Average_randomiser<DVM>::Average_randomiser(Parameter_set<DVM>& p,
											  const std::string& command,
                                              const std::string& what_it_is,
                                              const VECTOR& original_values,
											  const dvector index_range):index_range(index_range){
  // Construct the randomiser from the original values,
  //   the Parameter_set (from which get the range of years to be resampled from)
  //   and the first year to be randomised.
  DEBUG1("Average_randomiser::Average_randomiser");
  this->command = command;
  resample_from = new dvector(1,(int)index_range[2]-(int)index_range[1]+1);
  
  for (int i=(int)index_range[1]; i<=(int)index_range[2]; i++){
    (*resample_from)[i-index_range[1]+1] = value(original_values[i]);
	
  }
};

template<CDVM>
void Average_randomiser<DVM>::set(const VECTOR& values){
  // Rest the randomiser from the values,
   DEBUG1("Empirical_randomiser::set");
  for (int i=(int)index_range[1]; i<=(int)index_range[2]; i++){
    (*resample_from)[i-index_range[1]+1] = value(values[i]);
  }
}

template<CDVM>
void Average_randomiser<DVM>::apply(VECTOR& v, int first_random_index, long seed){
  // Sampling with replacement
  DEBUG1("Average_randomiser::apply");
  if (first_random_index > v.indexmax()){
    fatal(this->command+"\n No years to randomise in Average_randomiser::apply. Have you set the 'final' parameter correctly?");
  }
  DOUBLE temp = mean(*resample_from);
  for (int i=first_random_index; i<=v.indexmax(); i++){
    v[i] = temp;
  }
};

template<CDVM>
void Average_randomiser<DVM>::print(ostream& out){
  DEBUG2("Average_randomiser::print");
  out << "Average_randomiser for "<<this->command<<"\n"; 
  out << "resample from these values";
  out << (*resample_from);
};


template<CDVM>
Average_randomiser<DVM>::~Average_randomiser(){
  DEBUG2("~Average_randomiser()");
  delete resample_from;
}
template<CDVM>
Specified_randomiser<DVM>::Specified_randomiser(Parameter_set<DVM>& p,
											  const std::string& command,
                                              const std::string& what_it_is,
                                              const VECTOR& specified_values){
  // Construct the randomiser from the original values,
  //   the Parameter_set (from which get the range of years to be resampled from)
  //   and the first year to be randomised.
	DEBUG1("Specified_randomiser::Specified_randomiser");
	this->command = command;
	this->specified_values = new dvector(specified_values.indexmin(),specified_values.indexmax());
	for(int i= specified_values.indexmin();i<=specified_values.indexmax();i++){
		(*this->specified_values)[i]=value(specified_values[i]);
	}
};

template<CDVM>
void Specified_randomiser<DVM>::apply(VECTOR& v, int first_random_index, long seed){
  // Sampling with replacement
  DEBUG1("Specified_randomiser::apply");
  if (first_random_index > v.indexmax()){
    fatal(this->command+"\n No years to randomise in Specified_randomiser::apply. Have you set the 'final' parameter correctly?");}
  if (v.indexmax()-first_random_index != specified_values->indexmax()-specified_values->indexmin()){
    fatal(this->command+"\n Number of specified values  not equal to the length of the vector to be randomised in Specified_randomiser::apply. Have you set the 'final' parameter correctly?");}
  for (int i=first_random_index; i<=v.indexmax(); i++){
    v[i] = (*specified_values)[specified_values->indexmin()+i-first_random_index];
  }
};

template<CDVM>
void Specified_randomiser<DVM>::print(ostream& out){
  DEBUG2("Specified_randomiser::print");
  out << "Specified_randomiser for "<<this->command<<"\n"; 
  out << "specified_values:";
  out << (*specified_values)<<"\n";
};


template<CDVM>
Specified_randomiser<DVM>::~Specified_randomiser(){
  DEBUG2("~Specified_randomiser()");
  delete specified_values;
}

template<CDVM>
Fixed_randomiser<DVM>::Fixed_randomiser(Parameter_set<DVM>& p,
											  const std::string& command,
                                              const std::string& what_it_is,
                                              const VECTOR& original_values,
                                              int fixed_index){
  // Construct the randomiser from the original values,
  //   the Parameter_set (from which get the range of years to be resampled from)
  //   and the first year to be randomised.
	DEBUG1("Fixed_randomiser::Fixed_randomiser");
	this->command = command;
	this->fixed_index = fixed_index;
	resample_from = new dvector(original_values.indexmin(),original_values.indexmax());
	for(int i= resample_from->indexmin();i<=resample_from->indexmax();i++){
		(*resample_from)[i]=value(original_values)[i];
	}
};

template<CDVM>
void Fixed_randomiser<DVM>::set(const VECTOR& values){
  // Reset randomiser from values.
	DEBUG1("Fixed_randomiser::Fixed_randomiser");
	for(int i= resample_from->indexmin();i<=resample_from->indexmax();i++){
		(*resample_from)[i]=value(values)[i];
	}

};


template<CDVM>
void Fixed_randomiser<DVM>::apply(VECTOR& v, int first_random_index, long seed){
  // Sampling with replacement
	DEBUG1("Fixed_randomiser::apply");
	if (first_random_index > v.indexmax()){
		fatal(this->command+"\n No years to randomise in Fixed_randomiser::apply. Have you set the 'final' parameter correctly?");}
	for (int i=first_random_index; i<=v.indexmax(); i++){
		    v[i] = (*resample_from)[fixed_index];
		}
};

template<CDVM>
void Fixed_randomiser<DVM>::print(ostream& out){
  DEBUG2("Fixed_randomiser::print");
  out << "Fixed_randomiser for "<<this->command<<"\n"; 
  out << "fixed_index:"<<fixed_index<<"\n";
  out << "*resample_from:"<<*resample_from<<"\n";
};


template<CDVM>
Fixed_randomiser<DVM>::~Fixed_randomiser(){
  DEBUG2("~Fixed_randomiser()");
  delete this->resample_from;
}


template<CDVM>
Basic_transition<DVM>::Basic_transition(Parameter_set<DVM>& p,Basic_state<DVM>& s, int step)
:parameter_map(p.get_constant_vector("transition.parameter_map"))
{
	DEBUG1("Basic_transition::Basic_transition");
	this->p = &p;
	this->step=step;
	parameters=NULL;
	if(parameter_map.size()!=s.n_cols*s.n_cols)
		fatal(" size of transition.parameter_map should equal to the square of the size of PARTITION");
	if(!(min(parameter_map)==1 || min(parameter_map)==0))
		fatal(" min of transition.parameter_map should equal to 1 or 0");
	if(p.present("transition.parameters") && p.present("transition.parameter_names")){
		fatal("You have specified both transition.parameters and transition.parameter_names ");
	}                                    
	if(p.present("transition.parameters")){
		parameters = new VECTOR(p.get_estimable_vector("transition.parameters"));
		if(max(parameter_map)!=parameters->size())
            fatal(" max of transition.parameter_map should equal to size of transition.parameters");
	} else {
		parameter_names = p.get_vector_of_strings("transition.parameter_names");
		parameters = new VECTOR(1,parameter_names.size());
		parameters->initialize();
		if(max(parameter_map)!=parameter_names.size())
            fatal(" max of transition.parameter_map should equal to size of transition.parameter_names");
        parameter_names.insert(parameter_names.begin(),"");
	}   
	if (!parameter_names.empty()){
		for (int i=1; i<=parameter_names.size()-1;i++){
			string parname,partype,label;
            parname=parameter_names[i];
            partype=check_userparname(parname,p,"",label);
            if (partype=="estimable_vector"){
				is_base_parameters.push_back(1);
				base_parameter_labels.push_back(label);
            } else {
				is_base_parameters.push_back(0);
				base_parameter_labels.push_back("");
				if(!in(s.derived_parameters,parname)){
 					fatal("transition.parameter_names: "+parname +" is not a user defined base or derived parameter");
                }
			}
		}
		is_base_parameters.insert(is_base_parameters.begin(),-1);
		base_parameter_labels.insert(base_parameter_labels.begin(),"");
	}                      
}

template<CDVM>
MATRIX Basic_transition<DVM>::get_transition_at_class( Basic_state<DVM>& s,int year, int step)
{
	DEBUG2("Basic_transition::get_transition_at_class");
	this->get_transition_parameters(s,year,step);
	MATRIX transition_at_class(1,s.n_cols,1,s.n_cols) ;
	for(int i=1; i<= s.n_cols; i++){
       for(int j=1; j<=s.n_cols; j++){
            if(parameter_map[(i-1)*s.n_cols+j]==0){
                 transition_at_class[i][j]=0;
            }else{
                 transition_at_class[i][j]=(*parameters)[parameter_map[(i-1)*s.n_cols+j]];
            }
       }
	}  
	return transition_at_class;
}

template<CDVM>
VECTOR Basic_transition<DVM>::get_transition_parameters( Basic_state<DVM>& s,int year, int step)
{
	DEBUG2("Basic_transition::get_transition_parameters");
	if (!parameter_names.empty()){
			for (int i=1; i<=parameter_names.size()-1;i++){
				if (is_base_parameters[i]){
					(*parameters)[i]=s.base_parameters[parameter_names[i]]->get(year);
				} else {
					Derived_parameter<DVM>* dp=s.derived_parameters[parameter_names[i]];// should be ok by now
					(*parameters)[i]=dp->get(year,step);
					if ((*parameters)[i]==NA){
						fatal("transition.parameter_map: "+ parameter_names[i]+" is not updated i n year "+dtos(year)+ (step!=-1?"at step "+dtos(step):""));
					} 
				}
			}
	} 
	return *parameters;

}
template<CDVM>
int Basic_transition<DVM>:: is_transition_time_varying(Basic_state<DVM>& s){
	int time_varying=0;
	if (!parameter_names.empty()){
		for (int i=1; i<=parameter_names.size()-1;i++){
			if (is_base_parameters[i]){
				if(s.base_parameters[parameter_names[i]]->time_varying){
					time_varying = 1;
					break;
				}
			} else {
				if(s.derived_parameters[parameter_names[i]]->time_varying){
					time_varying =1;
					break;
				}
			}
		}
	}
	return time_varying;
}

template<CDVM>
int Basic_transition<DVM>::apply(Basic_state<DVM>& s, int year,Parameter_set<DVM>& p,Basic_requests<DVM>* requests, Basic_results<DVM>* results)
{
  DEBUG1("Basic_transition::apply");

  MATRIX transition_at_class = this->get_transition_at_class(s,year,this->step);
  MATRIX transpose_transition_at_class(1,s.n_cols,1,s.n_cols);
  for(int i=1; i<= s.n_cols; i++){
       if (fabs(sum(transition_at_class[i])-1)>DELTA){
            fatal("The sum of the transition.parameters for row of " + s.col_indices_names[i]+" should equal to 1!");
       }  
       for(int j=1; j<=s.n_cols; j++){
			if (transition_at_class[i][j]<0 || transition_at_class[i][j]>1){
				fatal("year "+itos(year)+" step "+itos(this->step)+" Transition probability from class " +itos(i)+" to class "+itos(j) +" is out of [0,1]");
			}  
            transpose_transition_at_class[j][i]=transition_at_class[i][j];     
       }
  } 
  //s.partition=transpose_transition_at_class*s.partition;
  VECTOR partition=s.partition;
  s.partition=0;
  for(int i=1;i<=s.n_cols;i++){
	  for(int j=1;j<=s.n_cols;j++){
		  if (transpose_transition_at_class[i][j]!=0){
			  s.partition[i]+=transpose_transition_at_class[i][j]*partition[j];
		  }
	  }
  }
  return 1;
}

template<CDVM>
void Basic_transition<DVM>::print(Basic_state<DVM>& s, ostream& out){
  DEBUG1("Basic_transition::print");
  out << "Basic_transition::print not implemented \n";
};

template<CDVM>
Basic_transition<DVM>::~Basic_transition()
{
     DEBUG2("~~Basic_transition");
     if(parameters!=NULL)
          delete parameters;                                         
                                          
}

template<CDVM>
Basic_recruitment<DVM>::Basic_recruitment(Parameter_set<DVM>& p, Basic_state<DVM>& s,int step)
{
  DEBUG1("Basic_recruitment<DVM>::Basic_recruitment");
  this->p = &p;
  this->step=step;
  vector<string> labels=p.get_command_labels("recruitment");
  classes=p.get_vector_of_strings("recruitment.classes");
  parameter_names=p.get_vector_of_strings("recruitment.parameter_names");
  classes.insert(classes.begin(),"");
  parameter_names.insert(parameter_names.begin(),"");
  if(classes.size()!=parameter_names.size()){
       fatal("The size of recruitment.classes not equal to the size of recruitment.parameter_names!");
  } 
  for(int i=1; i<=classes.size()-1;i++){
       if(s.valid_partition(classes[i])==0){
            fatal("The " +classes[i]+ " in recruitment.classes not a legal PARTITION names!");
       }
  }
}





template<CDVM>
VECTOR Basic_recruitment<DVM>::get_recruitment_at_class( Basic_state<DVM>& s,int year, int step)
{
	DEBUG2("Basic_recruitment::get_recruitment_at_class");
	VECTOR recruitment_at_class(1,parameter_names.size()-1);
	for (int i=1; i<=recruitment_at_class.size();i++){
		string parname;
		parname=parameter_names[i];
		Derived_parameter<DVM>* dp=0;
		dp=s.derived_parameters[parname];
		if (dp!=0){
			recruitment_at_class[i]=dp->get(year);
            if (recruitment_at_class[i]==NA){
				fatal("recruitment.parameter_names "+parname+" is not updated at step "+dtos(step)+" in year "+dtos(year));
            } 
		} else {
			fatal("recruitment.parameter_names "+parname +" not a derived parameter");
		}
	}
	return recruitment_at_class;
}

template<CDVM>
int Basic_recruitment<DVM>::is_recruitment_time_varying(Basic_state<DVM>& s){
	int time_varying=0;
	for (int i=1; i<=parameter_names.size()-1;i++){
		if(s.derived_parameters[parameter_names[i]]->time_varying){
			time_varying =1;
			break;
		}
	}
	return time_varying;
}

template<CDVM>
int Basic_recruitment<DVM>::apply(Basic_state<DVM>& s, int year,Parameter_set<DVM>& p,Basic_requests<DVM>* requests, Basic_results<DVM>* results)
{
	DEBUG1("Basic_recruitment::apply");
	VECTOR recruitment_at_class = this->get_recruitment_at_class(s,year,step);
	for (int i=1; i<=recruitment_at_class.size();i++){
		if (recruitment_at_class[i]<0){
			fatal("year "+itos(year)+" step "+itos(this->step)+" recruitment at class "+itos(i)+" is negative ");
		} 
		s.partition[s.col_names_indices[classes[i]]]+=recruitment_at_class[i];  
	}
	return 1;    
}

template<CDVM>
void Basic_recruitment<DVM>::print(Basic_state<DVM>& s, ostream& out){
  DEBUG1("Basic_recruitment::print");
  out << "Basic_recruitment::print not implemented \n";
};

template<CDVM>
Basic_recruitment<DVM>::~Basic_recruitment(){
  DEBUG2("~Basic_recruitment");
}

template<CDVM>
No_mortality<DVM>::No_mortality(Parameter_set<DVM>& p, Basic_state<DVM>& s, int step)
{
	DEBUG1("No_mortality<DVM>::no_mortality");
	this->step = step;
}

template<CDVM>
int No_mortality<DVM>::apply(Basic_state<DVM>& s, int year,Parameter_set<DVM>& p, Basic_requests<DVM>* requests, Basic_results<DVM>* results){
	DEBUG1("No_mortality::apply");
	VECTOR survival_at_class = this->get_survival_at_class(s,year,this->step);
	if (requests != 0){
		if (requests->total_survival_at_class){
			results->total_survival_at_class[year].insert(make_pair(this->step,survival_at_class));
		}
	}
  return 1;
};

template<CDVM>
void No_mortality<DVM>::print(Basic_state<DVM>& s, ostream& out){
  DEBUG1("No_mortality::print");
  out << "  none" << "\n\n";
};




template<CDVM>
VECTOR No_mortality<DVM>::get_survival_at_class( Basic_state<DVM>& s,int year, int step)
{
	VECTOR survival_at_class(1,s.n_cols);
	survival_at_class = 1;
	return survival_at_class;

}

template<CDVM>
VECTOR No_mortality<DVM>::get_survival_parameters( Basic_state<DVM>& s,int year, int step)
{
	return VECTOR(1);
}

template<CDVM>
int No_mortality<DVM>::is_survival_time_varying(Basic_state<DVM>& s){
	return 0;
}


template<CDVM>
Natural_only_by_element<DVM>::Natural_only_by_element(Parameter_set<DVM>& p,Basic_state<DVM>& s, int step, const dvector& surv_props)
:parameter_map(p.get_constant_vector("survival.parameter_map"))
{
     DEBUG1("Natural_only_by_element::Natural_only_by_element");
	 this->p = &p;
     this->surv_prop=surv_props[step];
     this->step=step;
     parameters=NULL;
     if(parameter_map.size()!=s.n_cols)
          fatal(" size of survival.parameter_map should equal to size of PARTITION");
     if(min(parameter_map)!=1)
          fatal(" min of survival.parameter_map should equal to 1");
     if(p.present("survival.parameters") && p.present("survival.parameter_names")){
          fatal("You have specified both survival.parameters and survival.parameter_names ");
     }                                    
     if(p.present("survival.parameters")){
         parameters = new VECTOR(p.get_estimable_vector("survival.parameters"));
         if(max(parameter_map)!=parameters->size())
             fatal(" max of survival.parameter_map should equal to size of survival.parameters");
     }else{
         parameter_names = p.get_vector_of_strings("survival.parameter_names");
         parameters = new VECTOR(1,parameter_names.size());
         parameters->initialize();
         if(max(parameter_map)!=parameter_names.size())
             fatal(" max of survival.parameter_map should equal to size of survival.parameter_names");
         parameter_names.insert(parameter_names.begin(),"");
	 }
	if (!parameter_names.empty()){
		for (int i=1; i<=parameter_names.size()-1;i++){
			string parname,partype,label;
            parname=parameter_names[i];
            partype=check_userparname(parname,p,"",label);
            if (partype=="estimable_vector"){
				is_base_parameters.push_back(1);
				base_parameter_labels.push_back(label);
            } else {
				is_base_parameters.push_back(0);
				base_parameter_labels.push_back("");
				if(!in(s.derived_parameters,parname)){
 					fatal("survival.parameter_names: "+parname +" is not a user defined base or derived parameter");
                }
			}
		}
		is_base_parameters.insert(is_base_parameters.begin(),-1);
		base_parameter_labels.insert(base_parameter_labels.begin(),"");
	}                      

}


template<CDVM>
int Natural_only_by_element<DVM>::apply(Basic_state<DVM>& s, int year,Parameter_set<DVM>& p,Basic_requests<DVM>* requests, Basic_results<DVM>* results){
	DEBUG1("Natural_only_by_element::apply");
    VECTOR survival_at_class=this->get_survival_at_class(s,year,this->step);
	for (int i=1;i<=survival_at_class.size();i++){
		if (survival_at_class[i]<0 || survival_at_class[i]>1){
			fatal("year "+itos(year)+" step "+itos(this->step)+" survival at class "+itos(i)+" is out of[0,1]");
		}
	}
    s.partition=elem_prod(s.partition,survival_at_class);  
	if (requests != 0){
		if (requests->total_survival_at_class){
			results->total_survival_at_class[year].insert(make_pair(this->step,survival_at_class));
		}
	}
    return 1;
};

template<CDVM>
void Natural_only_by_element<DVM>::print(Basic_state<DVM>& s, ostream& out){
  DEBUG1("Natural_only_by_element::print");
  out << "Natural_only_by_element::print not implemented \n";
};





template<CDVM>
VECTOR Natural_only_by_element<DVM>::get_survival_at_class( Basic_state<DVM>& s,int year, int step)
{
	DEBUG2("Natural_only_by_element::get_survival_at_class");
    this->get_survival_parameters(s,year,step);
	VECTOR survival_at_class(1,s.n_cols);
    for (int i=1; i<= parameter_map.size(); i++){
		survival_at_class[i]=(*parameters)[(int)parameter_map[i]];
        survival_at_class[i] = pow(survival_at_class[i],this->surv_prop);  
	}                                  
	return survival_at_class;
}

template<CDVM>
VECTOR Natural_only_by_element<DVM>::get_survival_parameters( Basic_state<DVM>& s,int year, int step)
{
	DEBUG2("Natural_only_by_element::get_survival_parameters");
	if (!parameter_names.empty()){
			for (int i=1; i<=parameter_names.size()-1;i++){
				if (is_base_parameters[i]){
					(*parameters)[i]= s.base_parameters[parameter_names[i]]->get(year);
				} else {
					Derived_parameter<DVM>* dp=s.derived_parameters[parameter_names[i]];// should be ok by now
					(*parameters)[i]=dp->get(year,step);
					if ((*parameters)[i]==NA){
						fatal("survival.parameter_map: "+ parameter_names[i]+" is not updated i n year "+dtos(year)+ (step!=-1?"at step "+dtos(step):""));
					} 
				}
			}
	} 
	return *parameters;
}

template<CDVM>
int Natural_only_by_element<DVM>:: is_survival_time_varying(Basic_state<DVM>& s){
	int time_varying=0;
	if (!parameter_names.empty()){
		for (int i=1; i<=parameter_names.size()-1;i++){
			if (is_base_parameters[i]){
				if(s.base_parameters[parameter_names[i]]->time_varying){
					time_varying = 1;
					break;
				}
			} else {
				if(s.derived_parameters[parameter_names[i]]->time_varying){
					time_varying =1;
					break;
				}
			}
		}
	}
	return time_varying;
}

template<CDVM>
Natural_only_by_element<DVM>::~Natural_only_by_element()
{
     DEBUG1("~Natural_only_by_element");  
     if(parameters!=NULL)
          delete parameters;                                         
}

template<CDVM>
Basic_fisheries<DVM>::Basic_fisheries(Parameter_set<DVM>& p, Basic_state<DVM>& s, int step,const dvector& surv_props,
                  const dvector& fishery_times, const std::vector<std::string>& fishery_names,
                  map<string,Selectivity<DVM>*>& all_selectivities,map<string,double>& fishery_initial_mortalities)
                  :parameter_map(p.get_constant_vector("survival.parameter_map")),
                  T(1,s.n_cols)
{
     DEBUG1("Basic_fisheries::Basic_fisheries");
     this->p = &p;
     this->surv_prop=surv_props[step];
     this->step=step;
     parameters=NULL;
     if(parameter_map.size()!=s.n_cols)
         fatal(" size of survival.parameter_map should equal to size of PARTITION");
     if(min(parameter_map)!=1)
         fatal(" min of survival.parameter_map should equal to 1");
     if(p.present("survival.parameters") && p.present("survival.parameter_names")){
         fatal("You have specified both survival.parameters and survival.parameter_names ");
     }                                    
     if(p.present("survival.parameters")){
         parameters = new VECTOR(p.get_estimable_vector("survival.parameters"));
         if(max(parameter_map)!=parameters->size())
             fatal(" max of survival.parameter_map should equal to size of survival.parameters");
     }else{
         parameter_names = p.get_vector_of_strings("survival.parameter_names");
         parameters = new VECTOR(1,parameter_names.size());
         parameters->initialize();
         if(max(parameter_map)!=parameter_names.size())
             fatal(" max of survival.parameter_map should equal to size of survival.parameter_names");
         parameter_names.insert(parameter_names.begin(),"");
     }
	if (!parameter_names.empty()){
		for (int i=1; i<=parameter_names.size()-1;i++){
			string parname,partype,label;
            parname=parameter_names[i];
            partype=check_userparname(parname,p,"",label);
            if (partype=="estimable_vector"){
				is_base_parameters.push_back(1);
				base_parameter_labels.push_back(label);
            } else {
				is_base_parameters.push_back(0);
				base_parameter_labels.push_back("");
				if(!in(s.derived_parameters,parname)){
 					fatal("survival.parameter_names: "+parname +" is not a user defined base or derived parameter");
                }
			}
		}
		is_base_parameters.insert(is_base_parameters.begin(),-1);
		base_parameter_labels.insert(base_parameter_labels.begin(),"");
	}                      
   

    string command;
    int count=-1;
	for (int i=1; i<=fishery_times.size(); i++){
		if (fishery_times[i]==step){
        // we have found a fishery which is in this time step: get its details
			count++;
            names.push_back(fishery_names[i]);
            command = "fishery[" + fishery_names[i] + "].";
            int est = p.present(command + "bycatches");
            int prop = p.present(command + "effort");
			std::string type;
            if(p.present(command + "bycatches") && p.present(command + "effort")){
                    fatal(command+"\n should specify bycatches or effort, not both");
			} else if (!p.present(command + "bycatches") && !p.present(command + "effort")){
                    fatal(command+"\n should specify bycatches or effort");
			} else if(p.present(command + "bycatches")){
					type = "est";
			} else type = "prop";
			types.push_back(type);

			int first_random_year;
			VECTOR* c_or_e_times_q_by_fishery=0;	//catch or effort times q
			Randomiser<DVM>* randomise_c_or_e_times_q_by_fishery=0;
		    dvector* years=0;
			dvector* future_years=0;
			dvector* model_years = new dvector(p.get_constant_vector(command+"years"));
			// prepare for randomised_catches based on randomisation_method if future_years is provided;
			// if future_years is not provided but randomisation_method is provided,calculate the future_years

			if(!p.present(command+"future_years")){
				if(p.get_int("final") > p.get_int("current") && p.present(command+"randomisation_method")){
					future_years = new dvector(1,p.get_int("final")-p.get_int("current"));
					for(int i=1;i<=future_years->size();i++){
						(*future_years)[i]=p.get_int("current")+i;
					}
				}
			} else {
				future_years = new dvector(p.get_constant_vector(command+"future_years"));
			}

			if(future_years !=0){
				if ( min(*model_years) < p.get_int("initial") || max(*model_years) > p.get_int("current") )
					fatal(command + "years should be in the range \"initial\" to \"current\" ");
                if ( min(*future_years) <= p.get_int("current") || max(*future_years) > p.get_int("final") )
					fatal(command + "future_years should be in the range \"current\" to \"final\" ");
				years = new dvector(*model_years & *future_years);
                for (int k=2; k<=years->indexmax(); k++){
                    if ((*years)[k] != ((*years)[k-1]+1)){
                         fatal(command +"years"+ "\n years should be consecutive integers (check also .future_years: the two should be consecutive when combined)");
                    }
				}
				c_or_e_times_q_by_fishery = new VECTOR(1,years->size());
				c_or_e_times_q_by_fishery->shift((int)((*years)[1]));
				std::string randomisation_method = p.get_string(command+"randomisation_method");

				if(type == "est"){
					if(p.present(command + "q"))
                         fatal(command+"q should not be defined with "+ command+"bycatches");
  					VECTOR model_catches = p.get_estimable_vector(command + "bycatches");
					if (model_catches.size() != model_years->size())
						fatal("For fishery " + fishery_names[i] + ", the number of bycatches supplied ( " + itos(model_catches.size()) + " ) is not the same as the number of years ( " + itos(model_years->size()) + " ).");
					if (min(model_catches)<0)
						fatal(command+"catch"+ "\n You have provided a negative catch" );
					model_catches.shift((int)((*years)[1]));
					for(int i=model_catches.indexmin();i<=model_catches.indexmax();i++){
						(*c_or_e_times_q_by_fishery)[i] = model_catches[i];
					}
					
					if (randomisation_method=="empirical"){  
						first_random_year = p.get_int(command+"first_random_year",p.get_int("current")+1);
						if (!in(*years,first_random_year))
							fatal(command+"first_random_year must be one of  'years' or 'future_years'");
						dvector year_range(1,2);
						if (p.present(command + "year_range")){
							if(p.get_constant_vector(command + "year_range").size()!=2)
								fatal("In " + command + "year_range, you must supply exactly 2 values\n");
							year_range = p.get_constant_vector(command + "year_range");
						} else {
							year_range[1] = (*model_years)[1];
							year_range[2] = (*model_years)[model_years->indexmax()];;
						}
						if(!in(*model_years,year_range[1]) || !in(*model_years,year_range[2]))
							fatal("In " + command + "year_range, the values must one of 'years'\n");
						if(year_range[1] > year_range[2])
							fatal("In " + command + "year_range, the values must be in increasing order\n");
						randomise_c_or_e_times_q_by_fishery = new Empirical_randomiser<DVM>(p,command,"bycatches",model_catches,year_range);			
					} else if (randomisation_method=="specified"){
						first_random_year = p.get_int(command+"first_random_year",p.get_int("current")+1);
						if(first_random_year != p.get_int("current")+1)
							fatal(command+"first_random_year should be current+1 for randomisation_method 'specified'");
						dvector future_catches=p.get_constant_vector(command+"future_catches");
						if (future_catches.size()!= future_years->size())
							fatal(command+"future_catches and future_years not of the same size");
						if (min(future_catches)<0)
							fatal(command+"future_catches,you provided negative future bycatches "); 
						future_catches.shift((int)((*future_years)[1]));
						randomise_c_or_e_times_q_by_fishery = new Specified_randomiser<DVM>(p,command,"bycatches",future_catches);
					} else if (randomisation_method=="fixed"){
						first_random_year = p.get_int(command+"first_random_year",p.get_int("current")+1);
						if(first_random_year != p.get_int("current")+1)
							fatal(command+"first_random_year should be current+1 for randomisation_method 'specified'");
						int fixed_year = p.get_constant(command+"fixed_year");
						if (!in(*model_years, fixed_year))
							fatal(command+"fixed_year is not one of the '.years'");
						randomise_c_or_e_times_q_by_fishery = new Fixed_randomiser<DVM>(p,command,"bycatches",model_catches,fixed_year);
					} else fatal("randomisation_method has to be one of 'empirical','specified', or 'fixed' for fisery "+fishery_names[i]+", which is of type 'est'");
				} else { //type == "prop"
  					VECTOR model_effort = p.get_estimable_vector(command + "effort");
					if (model_effort.size() != model_years->size())
						fatal("For fishery " + fishery_names[i] + ", the number of effort supplied ( " + itos(model_effort.size()) + " ) is not the same as the number of years ( " + itos(model_years->size()) + " ).");
					if (min(model_effort)<0)
						fatal(command+"effort"+ "\n You have provided a negative effort" );
					model_effort.shift((int)((*years)[1]));
					DOUBLE q = p.get_estimable(command+"q");
					if (q<0)
						fatal(command+"q"+ "\n You have provided a negative q" );
					VECTOR model_effort_times_q=model_effort*q;
					model_effort_times_q.shift((int)((*years)[1]));
					for(int i=model_effort_times_q.indexmin();i<=model_effort_times_q.indexmax();i++){
						(*c_or_e_times_q_by_fishery)[i] = model_effort_times_q[i];
					}
					if (randomisation_method=="specified"){
						first_random_year = p.get_int(command+"first_random_year",p.get_int("current")+1);
						if(first_random_year != p.get_int("current")+1)
							fatal(command+"first_random_year should be current+1 for randomisation_method 'specified'");
						dvector future_effort=p.get_constant_vector(command+"future_effort");
						if (future_effort.size()!= future_years->size())
							fatal(command+"future_effort and future_years not of the same size"); 
						if (min(future_effort)<0)
							fatal(command+"future_effort,you provided negative future effort "); 
						future_effort.shift((int)((*future_years)[1]));
						dvector future_effort_times_q=future_effort*value(q);
						future_effort_times_q.shift((int)((*future_years)[1]));
						randomise_c_or_e_times_q_by_fishery = new Specified_randomiser<DVM>(p,command,"bycatches",future_effort_times_q);
					} else if (randomisation_method=="fixed"){
						first_random_year = p.get_int(command+"first_random_year",p.get_int("current")+1);
						if(first_random_year != p.get_int("current")+1)
							fatal(command+"first_random_year should be current+1 for randomisation_method 'specified'");
						int fixed_year = p.get_constant(command+"fixed_year");
						if (!in(*model_years, fixed_year))
							fatal(command+"fixed_year is not one of the 'years'");
						randomise_c_or_e_times_q_by_fishery = new Fixed_randomiser<DVM>(p,command,"bycatches",model_effort_times_q,fixed_year);
					} else fatal("randomisation_method has to be one of 'specified' or 'fixed' for fisery "+fishery_names[i]+", which is of type 'prop'");
				}
			} else { //no randomisation because final<=current or randomisation is not provided)
				years = new dvector(p.get_constant_vector(command+"years"));
				if ( min(*years) < p.get_int("initial") || max(*years) > p.get_int("current") )
					fatal(command + "years should be in the range \"initial\" to \"current\" ");
                for (int k=2; k<=years->indexmax(); k++){
                    if ((*years)[k] != ((*years)[k-1]+1)){
                         fatal(command +"years"+ "\n years should be consecutive integers (check also .future_years: the two should be consecutive when combined)");
                    }
				}
				if(type=="est"){
					if(p.present(command + "q"))
                         fatal(command+"q should not be defined with "+ command+"bycatches");
					c_or_e_times_q_by_fishery = new VECTOR(p.get_estimable_vector(command + "bycatches"));
				} else {
					c_or_e_times_q_by_fishery = new VECTOR(p.get_constant_vector(command + "effort")*p.get_estimable(command+"q"));
				}
                if (c_or_e_times_q_by_fishery->size() != years->size()){
                 fatal("For fishery " + fishery_names[i] + ", the number of bycatches supplied ( " + itos(c_or_e_times_q_by_fishery->size()) + " ) is not the same as the number of years ( " + itos(years->size()) + " ).");
                }   
				if (min(*c_or_e_times_q_by_fishery)<0)
                    fatal(command+"catch"+ "\n You have provided a negative catch" );
				c_or_e_times_q_by_fishery->shift((int)((*years)[1]));
				randomise_c_or_e_times_q_by_fishery =0;
				first_random_year =0;
			}
			bycatches_or_effort_times_q.push_back(*c_or_e_times_q_by_fishery);
			randomise_bycatches_or_effort_times_q.push_back(randomise_c_or_e_times_q_by_fishery);
			first_random_years.push_back(first_random_year);
			if(!c_or_e_times_q_by_fishery) delete c_or_e_times_q_by_fishery;
            if(!years) delete years;
			if(!model_years) delete model_years;
			if(!future_years) delete future_years;
            U_max.push_back(p.get_constant(command + "U_max"));
            if(U_max[count]<0 || U_max[count]>1){
				fatal(command+"U_max"+ "\n should be between 0 and 1");
            }
            initial_mortalities.push_back(fishery_initial_mortalities[fishery_names[i]]); 
            std::string sel_name = p.get_string(command+"selectivity");
            if (!in(all_selectivities,sel_name)){
				fatal("Unrecognised selectivity " + sel_name + " in fishery block");
            }
            selectivities.push_back(all_selectivities[sel_name]);
          }
     }
     n_fisheries_this_step = names.size();

}
template<CDVM>
void Basic_fisheries<DVM>::randomise(long seed){
	DEBUG1("Basic_fisheries::randomise");
	for(int i=0;i<randomise_bycatches_or_effort_times_q.size();i++){
		if(randomise_bycatches_or_effort_times_q[i]!=0){
			randomise_bycatches_or_effort_times_q[i]->apply(bycatches_or_effort_times_q[i],first_random_years[i],seed);
		}
	}
}
template<CDVM>
int Basic_fisheries<DVM>::apply(Basic_state<DVM>& s, int year,Parameter_set<DVM>& p,Basic_requests<DVM>* requests, Basic_results<DVM>* results){
	DEBUG1("Basic_fisheries::apply");
    VECTOR survival_at_class(1,s.n_cols);
    VECTOR partition(s.partition);
    survival_at_class=1;
    // Only apply natural mortality if the proportion at this step is positive 
    // otherwise the derived parameters may not be able be evaluated
    if (this->surv_prop>0){
		survival_at_class = this->get_survival_at_class(s,year,this->step);
		for (int i=1;i<=survival_at_class.size();i++){
			if (survival_at_class[i]<0 || survival_at_class[i]>1){
				fatal("year "+itos(year)+" step "+itos(this->step)+" survival at class "+itos(i)+" is out of[0,1]");
			}
		}
    }

	T = survival_at_class;
    partition=elem_prod(s.partition,survival_at_class);  
    VECTOR selected_biomass(0,n_fisheries_this_step-1);
    selected_biomass.initialize();
    VECTOR U(0,n_fisheries_this_step-1);
    limit_exceeded = 0;
    for (int f=0; f<n_fisheries_this_step; f++){
		if (year < bycatches_or_effort_times_q[f].indexmin() || year > bycatches_or_effort_times_q[f].indexmax()){
			this_bycatch_or_effort_times_q = 0;
        } else {
            this_bycatch_or_effort_times_q = bycatches_or_effort_times_q[f][year];
        }
        if (this_bycatch_or_effort_times_q < 0){
			fatal("You have provided a negative catch for fishery "+names[f]+" in year "+itos(year));
        } else {
			selected_biomass[f] = partition * this->selectivities[f]->get_selectivity_at_class(s,year,this->step); 
            if (selected_biomass[f]<=ZERO){
				fatal("Selected biomass in fishery " + names[f] + " in year " + itos(year) + " is zero.");
            }
            if (this_bycatch_or_effort_times_q==0){
				if (year<p.get_int("initial")){ // we are in the state if initialisation
					U[f] = initial_mortalities[f];    
					this_bycatch_or_effort_times_q = selected_biomass[f]*U[f];
				} else                                            
					U[f] = 0;        
			} else {
				if(types[f]=="est"){
					if (this_bycatch_or_effort_times_q / selected_biomass[f]>U_max[f]){
						U[f]=U_max[f];
						limit_exceeded=1;
						if (results != 0) results->fishing_pressure_limit_exceeded = 1;
					} else       
						 U[f] = this_bycatch_or_effort_times_q / selected_biomass[f];
				} else {
					if (this_bycatch_or_effort_times_q >U_max[f]){
						U[f]=U_max[f];
						limit_exceeded=1;
						if (results != 0) results->fishing_pressure_limit_exceeded = 1;
					} else       
						 U[f] = this_bycatch_or_effort_times_q;
				}
			}
			partition *=1-U[f];
		}
		T=T-elem_prod(T,U[f]*this->selectivities[f]->get_selectivity_at_class(s,year,this->step));                   
	}//for
         
    //now record results
    if (requests != 0){        
		for (int f=0; f<n_fisheries_this_step; f++){
			if (requests->actual_catches){
				results->actual_catches[year][names[f]] = U[f] * selected_biomass[f];
				results->specified_catches[year][names[f]] = types[f]=="est"?this_bycatch_or_effort_times_q:this_bycatch_or_effort_times_q*selected_biomass[f];
            }
            if (requests->fishing_pressure){
               results->fishing_pressure[year][names[f]] = U[f];
            } 
        }
		if (requests->total_survival_at_class){
			results->total_survival_at_class[year].insert(make_pair(this->step,T));
		}
	 }
     s.partition *= T;
     return limit_exceeded;
}


template<CDVM>
void Basic_fisheries<DVM>::print(Basic_state<DVM>& s, ostream& out){
	DEBUG1("Basic_fisheries::print");
	out << "Basic_fisheries::print not implemented \n";
	for(int i=0;i<randomise_bycatches_or_effort_times_q.size();i++){
		if(randomise_bycatches_or_effort_times_q[i]!=0)
			randomise_bycatches_or_effort_times_q[i]->print(out);
	}
	out<<"\n";
}



template<CDVM>
VECTOR Basic_fisheries<DVM>::get_survival_at_class( Basic_state<DVM>& s,int year, int step)
{
	DEBUG2("Basic_fisheries::get_survival_at_class");
    this->get_survival_parameters(s,year,step);
	VECTOR survival_at_class(1,s.n_cols);
    survival_at_class=1;
    for (int i=1; i<= parameter_map.size(); i++){
		survival_at_class[i]=(*parameters)[(int)parameter_map[i]];
        survival_at_class[i] = pow(survival_at_class[i],this->surv_prop);  
	}                                  
	return survival_at_class;
}

template<CDVM>
VECTOR Basic_fisheries<DVM>::get_survival_parameters( Basic_state<DVM>& s,int year, int step)
{
	DEBUG2("Basic_fisheries::get_survival_parameters");
	if (!parameter_names.empty()){
			for (int i=1; i<=parameter_names.size()-1;i++){
				if (is_base_parameters[i]){
					(*parameters)[i]= s.base_parameters[parameter_names[i]]->get(year);
				} else {
					Derived_parameter<DVM>* dp=s.derived_parameters[parameter_names[i]];// should be ok by now
					(*parameters)[i]=dp->get(year,step);
					if ((*parameters)[i]==NA){
						fatal("survival.parameter_map: "+ parameter_names[i]+" is not updated i n year "+dtos(year)+ (step!=-1?"at step "+dtos(step):""));
					} 
				}
			}
	} 
	return *parameters;
}

template<CDVM>
int Basic_fisheries<DVM>:: is_survival_time_varying(Basic_state<DVM>& s){
	int time_varying=0;
	if (!parameter_names.empty()){
		for (int i=1; i<=parameter_names.size()-1;i++){
			if (is_base_parameters[i]){
				if(s.base_parameters[parameter_names[i]]->time_varying){
					time_varying = 1;
					break;
				}
			} else {
				if(s.derived_parameters[parameter_names[i]]->time_varying){
					time_varying =1;
					break;
				}
			}
		}
	}
	return time_varying;
}

template<CDVM>
Basic_fisheries<DVM>::~Basic_fisheries()
{
    DEBUG2("~Basic_fisheries");
	for(int i=0;i<randomise_bycatches_or_effort_times_q.size();i++){
		if(randomise_bycatches_or_effort_times_q[i] !=0) delete randomise_bycatches_or_effort_times_q[i];
	}
}

template<CDVM>
Basic_initialisation_data<DVM>::Basic_initialisation_data(Parameter_set<DVM>& p, Basic_state<DVM>& s)
: command  ("initialisation.")
, parameter_map (p.get_constant_vector(command+"parameter_map",dvector("{-1}")))
{
	DEBUG1("Basic_initialization_data::Basic_initialisation_data");                                                                             
	
	parameters=0;
	Ipartition =0; 
 
	if(p.present(command+"N0"))
		initial_run= true;
	else 
		initial_run=false; 
	if(initial_run){
		if(p.present(command+"parameter_map")){
			fatal("You have specified both initialisation.NO and initialisation.parameter_map, use parameter mapping in a different initialisation method!" );
		}
		if(p.present(command+"parameters")){
			fatal("You have specified both initialisation.NO and initialisation.parameters, use parameter mapping in a different initialisation method!" );
		}
		if(p.present(command+"parameter_names")){
			fatal("You have specified both initialisation.NO and parameter_names.parameters, use parameter mapping in a different initialisation method!" );
		}
		n_equilibrium=p.get_int(command+"n_equilibrium");
		if(n_equilibrium<=0){
			fatal("initialisation.n_equilibrium should be greater than zero!");
		}	 
		N0=p.get_estimable(command+"N0");
		if(N0<=0){
			fatal("initialisation.N0 should be greater than zero!");
		}                
                    
		Ipartition=new dvector(p.get_constant_vector(command+"Ipartition"));
		if(Ipartition->size()!= s.n_cols){
			fatal("The size of initialisation.Ipartition not equal to the n_classes!");
		}
		for(int i=1; i<=Ipartition->size();i++){
			if((*Ipartition)[i]!=1 && (*Ipartition)[i]!=0)
				fatal("initialisation.Ipartition should only contain 0 or 1!"); 
			if(sum(*Ipartition)<1)
				fatal("initialisation.Ipartition should contain at least one '1'!"); 
		}              
	}else{     
		if(p.present(command+"parameters") && p.present(command+"parameter_names")){
			fatal("You have specified both parameters and parameter_names for"+command);
		}                                    
		if(parameter_map.size()!=s.n_cols)
			fatal(" size of initialisation.parameter_map should equal to size of PARTITION");
		if(min(parameter_map)!=1)
			fatal(" min of "+ command+"parameter_map" +" should equal to 1");
		if(p.present(command+"parameters")){
			parameters = new VECTOR(p.get_estimable_vector(command+"parameters"));
			if(max(parameter_map)!=parameters->size())
				fatal(" max of "+ command+"parameter_map should equal to size of "+command+"parameters");
			} else {
			parameter_names = p.get_vector_of_strings(command+"parameter_names");
			parameters = new VECTOR(1,parameter_names.size());
			parameters->initialize();
			if(max(parameter_map)!=parameter_names.size())
				fatal(" max of "+command+"parameter_map should equal to size of "+command+"parameter_names");
			parameter_names.insert(parameter_names.begin(),"");
			}
		if (!parameter_names.empty()){
			for (int i=1; i<=parameter_names.size()-1;i++){
				string parname,partype,label;
				parname=parameter_names[i];
				partype=check_userparname(parname,p,"",label);
				if (partype=="estimable_vector"){
					is_base_parameters.push_back(1);
					base_parameter_labels.push_back(label);
				} else {
					is_base_parameters.push_back(0);
					base_parameter_labels.push_back("");
					if(!in(s.derived_parameters,parname)){
 						fatal(command+"parameter_names: "+parname +" is not a user defined base or derived parameter");
					}
				}
			}
			is_base_parameters.insert(is_base_parameters.begin(),-1);
			base_parameter_labels.insert(base_parameter_labels.begin(),"");
		} 
	}
}

template<CDVM>
VECTOR Basic_initialisation_data<DVM>::get_initialisation_at_class( Basic_state<DVM>& s,int year, int step)
{
	DEBUG2("Basic_initialisation_data::get_initialisation_at_class");
	this->get_initialisation_parameters(s,year,step);
	VECTOR initialisation_at_class(1,s.n_cols);
    for (int i=1; i<= parameter_map.size(); i++){
		initialisation_at_class[i]=(*parameters)[(int)parameter_map[i]];
	}                                  
	return initialisation_at_class;
}

template<CDVM>
VECTOR Basic_initialisation_data<DVM>::get_initialisation_parameters( Basic_state<DVM>& s,int year, int step)
{
	DEBUG2("Basic_initialisation_data::get_initialisation_parameters");
	if (!parameter_names.empty()){
			for (int i=1; i<=parameter_names.size()-1;i++){
				if (is_base_parameters[i]){
					(*parameters)[i]=s.base_parameters[parameter_names[i]]->get(year);
				} else {
					Derived_parameter<DVM>* dp=s.derived_parameters[parameter_names[i]];// should be ok by now
					(*parameters)[i]=dp->get(year,step);
					if ((*parameters)[i]==NA){
						fatal("initialisation.parameter_map: "+ parameter_names[i]+" is not updated in year "+dtos(year)+ (step!=-1?"at step "+dtos(step):""));
					} 
				}
			}
	} 
	return *parameters;

}

template<CDVM>
void Basic_initialisation_data<DVM>::print(Basic_state<DVM>& s, ostream& out){
  DEBUG1("Basic_initialization_data::print");
  out << "Basic_initialization_data::print not implemented \n";
};

template<CDVM>
Basic_initialisation_data<DVM>::~Basic_initialisation_data(){
  DEBUG2("~Basic_initialization_data"); 
  if(Ipartition != 0)
       delete Ipartition;
  if(parameters !=0)
       delete parameters;
            
}





template<CDVM>
Selectivity<DVM>::Selectivity(Parameter_set<DVM>& p, Basic_state<DVM>& s,const std::string& _label)
  : label(_label)
  , command("selectivity["+label+"].")
  , parameter_map (p.get_constant_vector(command+"parameter_map"))
{
	DEBUG1("Selectivity::Selectivity");
   this->p = &p;
   if(p.present(command+"parameters") && p.present(command+"parameter_names")){
          fatal("You have specified both parameters and parameter_names for"+command);
    }                                    
	if(parameter_map.size()!=s.n_cols)
		fatal(" size of selectivity.parameter_map should equal to size of PARTITION");
    if(min(parameter_map)!=1)
          fatal(" min of "+ command+"parameter_map" +" should equal to 1");
     if(p.present(command+"parameters")){
         parameters = new VECTOR(p.get_estimable_vector(command+"parameters"));
         if(max(parameter_map)!=parameters->size())
             fatal(" max of "+ command+"parameter_map should equal to size of "+command+"parameters");
     }else{
         parameter_names = p.get_vector_of_strings(command+"parameter_names");
         parameters = new VECTOR(1,parameter_names.size());
         parameters->initialize();
         if(max(parameter_map)!=parameter_names.size())
             fatal(" max of "+command+"parameter_map should equal to size of "+command+"parameter_names");
		 parameter_names.insert(parameter_names.begin(),"");
	 }

	if (!parameter_names.empty()){
		for (int i=1; i<=parameter_names.size()-1;i++){
			string parname,partype,label;
            parname=parameter_names[i];
            partype=check_userparname(parname,p,"",label);
            if (partype=="estimable_vector"){
				is_base_parameters.push_back(1);
				base_parameter_labels.push_back(label);
            } else {
				is_base_parameters.push_back(0);
				base_parameter_labels.push_back("");
				if(!in(s.derived_parameters,parname)){
 					fatal(command+"parameter_names: "+parname +" is not a user defined base or derived parameter");
                }
			}
		}
		is_base_parameters.insert(is_base_parameters.begin(),-1);
		base_parameter_labels.insert(base_parameter_labels.begin(),"");
	}
}



template<CDVM>
VECTOR Selectivity<DVM>::get_selectivity_at_class( Basic_state<DVM>& s,int year,int step){
    DEBUG2("Selectivity::get_selectivity_at_class");
	this->get_selectivity_parameters(s,year,step);
	VECTOR at_class(1,parameter_map.size());
	for (int i=1; i<=at_class.size();i++){
		at_class[i]=(*parameters)[parameter_map[i]];
	}
	return at_class;
}
template<CDVM>
VECTOR Selectivity<DVM>::get_selectivity_parameters( Basic_state<DVM>& s,int year,int step){
    DEBUG2("Selectivity::get_selectivity_parameters");
	if (!parameter_names.empty()){
			for (int i=1; i<=parameter_names.size()-1;i++){
				if (is_base_parameters[i]){
					(*parameters)[i]=s.base_parameters[parameter_names[i]]->get(year);
				} else {
					Derived_parameter<DVM>* dp=s.derived_parameters[parameter_names[i]];// should be ok by now
					(*parameters)[i]=dp->get(year,step);
					if ((*parameters)[i]==NA){
						fatal(command+"parameter_map: "+ parameter_names[i]+" is not updated i n year "+dtos(year)+ (step!=-1?"at step "+dtos(step):""));
					} 
				}
			}
	} 
	return *parameters;
}

template<CDVM>
int Selectivity<DVM>:: is_selectivity_time_varying(Basic_state<DVM>& s){
	int time_varying=0;
	if (!parameter_names.empty()){
		for (int i=1; i<=parameter_names.size()-1;i++){
			if (is_base_parameters[i]){
				if(s.base_parameters[parameter_names[i]]->time_varying){
					time_varying = 1;
					break;
				}
			} else {
				if(s.derived_parameters[parameter_names[i]]->time_varying){
					time_varying =1;
					break;
				}
			}
		}
	}
	return time_varying;
}

template<CDVM>
void Selectivity<DVM>::print(ostream& out){
	DEBUG1("Selectivity::print");
	out<<"label:"<<label<<"\n";
	out<<"\n";
}

template<CDVM>
Selectivity<DVM>::~Selectivity(){
	DEBUG2("Selectivity::~Selectivity");
	if(parameters!=0) delete parameters;
}

template<CDVM>
Resight_p<DVM>::Resight_p(Parameter_set<DVM>& p, Basic_state<DVM>& s,const std::string& _label)
  : label(_label)
  , command("resight_p["+label+"].")
  , parameter_map (p.get_constant_vector(command+"parameter_map"))
{
	DEBUG1("Resight_p::Resight_p");
	this->p = &p;
    if(p.present(command+"parameters") && p.present(command+"parameter_names")){
          fatal("You have specified both parameters and parameter_names for"+command);
    }                                    
	if(parameter_map.size()!=s.n_cols)
		fatal(" size of resight_p.parameter_map should equal to size of PARTITION");
    if(min(parameter_map)!=1)
          fatal(" min of "+ command+"parameter_map" +" should equal to 1");
     if(p.present(command+"parameters")){
         parameters = new VECTOR(p.get_estimable_vector(command+"parameters"));
         if(max(parameter_map)!=parameters->size())
             fatal(" max of "+ command+"parameter_map should equal to size of "+command+"parameters");
     }else{
         parameter_names = p.get_vector_of_strings(command+"parameter_names");
         parameters = new VECTOR(1,parameter_names.size());
         parameters->initialize();
         if(max(parameter_map)!=parameter_names.size())
             fatal(" max of "+command+"parameter_map should equal to size of "+command+"parameter_names");
		 parameter_names.insert(parameter_names.begin(),"");
	 }

	if (!parameter_names.empty()){
		for (int i=1; i<=parameter_names.size()-1;i++){
			string parname,partype,label;
            parname=parameter_names[i];
            partype=check_userparname(parname,p,"",label);
            if (partype=="estimable_vector"){
				is_base_parameters.push_back(1);
				base_parameter_labels.push_back(label);
            } else {
				is_base_parameters.push_back(0);
				base_parameter_labels.push_back("");
				if(!in(s.derived_parameters,parname)){
 					fatal(command+"parameter_names: "+parname +" is not a user defined base or derived parameter");
                }
			}
		}
		is_base_parameters.insert(is_base_parameters.begin(),-1);
		base_parameter_labels.insert(base_parameter_labels.begin(),"");
	}
}


template<CDVM>
VECTOR Resight_p<DVM>::get_resight_p_at_class(Basic_state<DVM>& s,int year,int step){
	DEBUG2("Resight_p::get_resight_p_at_class");
	this->get_resight_p_parameters(s,year,step);
	VECTOR at_class(1,parameter_map.size());
	for (int i=1; i<=at_class.size();i++){
		at_class[i]=(*parameters)[parameter_map[i]];
	}
	return at_class;
}
template<CDVM>
VECTOR Resight_p<DVM>::get_resight_p_parameters( Basic_state<DVM>& s,int year,int step){
	DEBUG2("Resight_p::get_resight_p_parameters");
	if (!parameter_names.empty()){
			for (int i=1; i<=parameter_names.size()-1;i++){
				if (is_base_parameters[i]){
					(*parameters)[i]=s.base_parameters[parameter_names[i]]->get(year);
				} else {
					Derived_parameter<DVM>* dp=s.derived_parameters[parameter_names[i]];// should be ok by now
					(*parameters)[i]=dp->get(year,step);
					if ((*parameters)[i]==NA){
						fatal(command+"parameter_map: "+ parameter_names[i]+" is not updated in year "+dtos(year)+ (step!=-1?"at step "+dtos(step):""));
					} 
				}
			}
	} 
	return *parameters;
}

template<CDVM>
int Resight_p<DVM>:: is_resight_p_time_varying(Basic_state<DVM>& s){
	int time_varying=0;
	if (!parameter_names.empty()){
		for (int i=1; i<=parameter_names.size()-1;i++){
			if (is_base_parameters[i]){
				if(s.base_parameters[parameter_names[i]]->time_varying){
					time_varying = 1;
					break;
				}
			} else {
				if(s.derived_parameters[parameter_names[i]]->time_varying){
					time_varying =1;
					break;
				}
			}
		}
	}
	return time_varying;
}

template<CDVM>
void Resight_p<DVM>::print(ostream& out){
	DEBUG1("Resight_p::print");
	out<<"label:"<<label<<"\n";
	out<<"\n";
}

template<CDVM>
Resight_p<DVM>::~Resight_p(){
	DEBUG2("Resight_p::~Resight_p");
	if(parameters!=0) delete parameters;
}



//############################## END OF POPULATION PROCESSES.cpp ##############################
template class Lognormal_randomiser<double, dvector, dmatrix>;
template class Normal_randomiser<double, dvector, dmatrix>;
template class Empirical_randomiser<double, dvector, dmatrix>;
template class Average_randomiser<double, dvector, dmatrix>;
template class Specified_randomiser<double, dvector, dmatrix>;
template class Fixed_randomiser<double, dvector, dmatrix>;
template class Basic_transition<double, dvector, dmatrix>;
template class Basic_recruitment<double, dvector, dmatrix>;
template class No_mortality<double, dvector, dmatrix>;
template class Natural_only_by_element<double, dvector, dmatrix>;
template class Basic_fisheries<double, dvector, dmatrix>;
template class Basic_initialisation_data<double, dvector, dmatrix>;
template class Selectivity<double, dvector, dmatrix>;
template class Resight_p<double, dvector, dmatrix>;

template class Lognormal_randomiser<dvariable, dvv, dvm>;
template class Normal_randomiser<dvariable, dvv, dvm>;
template class Empirical_randomiser<dvariable, dvv, dvm>;
template class Average_randomiser<dvariable, dvv, dvm>;
template class Specified_randomiser<dvariable, dvv, dvm>;
template class Fixed_randomiser<dvariable, dvv, dvm>;
template class Basic_transition<dvariable, dvv, dvm>;
template class Basic_recruitment<dvariable, dvv, dvm>;
template class No_mortality<dvariable, dvv, dvm>;
template class Natural_only_by_element<dvariable, dvv, dvm>;
template class Basic_fisheries<dvariable, dvv, dvm>;
template class Basic_initialisation_data<dvariable, dvv, dvm>;
template class Selectivity<dvariable, dvv, dvm>;
template class Resight_p<dvariable, dvv, dvm>;
