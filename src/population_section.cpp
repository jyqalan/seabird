// const char* time_stamp = "$Date: 2008-05-20 17:02:05 +1200 (Tue, 20 May 2008) $\n";
// const char* population_section_cpp_id = "$Id: population_section.cpp 1894 2008-05-20 05:02:05Z fud $\n";

//############################## POPULATION SECTION ##############################
#include "development.h"
#include "population_section.h"
#include "parser.h"

//////////////////////////////////////////////////////////////////////////////////
template<CDVM>
Basic_population_section<DVM>::Basic_population_section(Parameter_set<DVM>& p,Parameter_set<DVM>& e,Print_requests *_print_requests)
  : state(p,e),requests(p),results(p)
 { 
  DEBUG0("Basic_population_section::Basic_population_section");
  annual_cycle = new Basic_annual_cycle<DVM>(p,state);
  print_requests = _print_requests;
  set_annual_cycle(p);
  set_requests(p);
}

template<CDVM>
void Basic_population_section<DVM>::run_model(int to,Parameter_set<DVM>& p,Parameter_set<DVM>& e)
{
     DEBUG0("Basic_population_section::run_model");     
     if (to==0) to=annual_cycle->current;
     results.empty();
     set_initial_state(to,p,e);
     
     if (print_requests->population_section){
        annual_cycle->print(state,cout);
        cout << '\n';
     }
     
     if (print_requests->requests){
        requests.print(state,cout);
        cout << '\n';
     }
     
     if (print_requests->initial_state){
        cout << "Initial state:\n";
        state.print(cout);
        cout << '\n';
     }
     for (int year = annual_cycle->initial; year <= to; year++){
          annual_cycle->do_year(state,print_requests->state_every_step,"normal",year,p,e,&requests,&results);
          if (print_requests->state_annually){
             cout << "State at the end of year " << year << ":\n";
             state.print(cout);
             cout << '\n';
          }
     }
     if (print_requests->final_state){
        cout << "Final state:\n";
        state.print(cout);
        cout << '\n';
     }
     
     if (print_requests->results){
        results.print(state,requests,cout);
        cout << '\n';
     }
     
}

template<CDVM>
void Basic_population_section<DVM>::set_initial_state(int to,Parameter_set<DVM>& p,Parameter_set<DVM>& e){
	DEBUG0("set_initial_state");
	state.initialise_partition();
	if(annual_cycle->initialisation->initial_run){
		for(int i=0;i<state.derived_parameter_names.size();i++){
			state.derived_parameters[state.derived_parameter_names[i]]->initialise(annual_cycle->initial-annual_cycle->initialisation->n_equilibrium,annual_cycle->initial-1,p,e,state);
		}
		state.partition=(annual_cycle->initialisation->N0)/state.n_cols;
		for (int year = annual_cycle->initial-annual_cycle->initialisation->n_equilibrium; year < annual_cycle->initial; year++){
			DOUBLE pre_Ninit,Ninit;
			if(requests.lambda && (year== annual_cycle->initial-1)){
				pre_Ninit=sum(state.partition);
				if(fabs(pre_Ninit)<DELTA){
					fatal("At the begining of the last annual cycle of initialisation under proportional equilibrim condition, the partition is zero!");
				}
			}                     
			annual_cycle->do_year(state,0,"proportional_equilibrium",year,p,e);
			if(requests.lambda && year== (annual_cycle->initial-1)){
				Ninit=sum(state.partition);
				results.lambda=Ninit/pre_Ninit;
			}                     
		}
		if(fabs(sum(state.partition))<DELTA){
			fatal("After initialisation under proportional equilibrim condition, the partition is zero!");
		}
		VECTOR proportion(1,state.n_cols);
		proportion=state.partition/sum(state.partition);
		state.partition=annual_cycle->initialisation->N0*proportion/(*(annual_cycle->initialisation->Ipartition)*proportion);
		// re-initialise derived parameters for model run
		for(int i=0;i<state.derived_parameter_names.size();i++){
			state.derived_parameters[state.derived_parameter_names[i]]->initialise(annual_cycle->initial,to,p,e,state);
		}    
	}else{
		for(int i=0;i<state.derived_parameter_names.size();i++){
			state.derived_parameters[state.derived_parameter_names[i]]->initialise(annual_cycle->initial,to,p,e,state);
		}    
		VECTOR initialiation_at_class = annual_cycle->initialisation->get_initialisation_at_class(state,annual_cycle->initial-1,-1);
			for(int i=1;i<=initialiation_at_class.size();i++){
				if (initialiation_at_class[i]<0){
					fatal("initialiation at class "+itos(i)+" is negative");
				}
			}
		state.partition=initialiation_at_class;
		if(fabs(sum(state.partition))<DELTA){
			fatal("After initialisation, the partition is zero!");
		}
  }             
   
}
template<CDVM>
void Basic_population_section<DVM>::set_annual_cycle(Parameter_set<DVM>& p){
  DEBUG0("set_annual_cycle");
  delete annual_cycle;
  annual_cycle = new Basic_annual_cycle<DVM>(p,state);
}


template<CDVM>
void Basic_population_section<DVM>::set_requests(Parameter_set<DVM>& p){
  // Fill in requests: initialize members of results as necessary.
  DEBUG0("set_requests");
  requests.actual_catches = p.get_int("requests.actual_catches",0);
  requests.fishing_pressure = p.get_int("requests.fishing_pressure",0);
  requests.lambda = p.get_int("requests.lambda",0);
  requests.total_survival_at_class = p.get_int("requests.total_survival_at_class",0);


  requests.abundance = std::map<std::string,Abundance_request<DVM> >();
  int n_abundance_requests = p.get_command_count("abundance");
  requests.abundance_labels = p.get_command_labels("abundance");
  for (int i=0; i<n_abundance_requests; i++){
    std::string label = requests.abundance_labels[i];
    requests.abundance.insert(make_pair(label,Abundance_request<DVM>(p,state,label)));
  }

  requests.numbers_at = std::map<std::string,Numbers_at_request<DVM> >();
  int n_numbers_at_requests = p.get_command_count("numbers_at");
  requests.numbers_at_labels = p.get_command_labels("numbers_at");
  for (int i=0; i<n_numbers_at_requests; i++){
    std::string label = requests.numbers_at_labels[i];
    requests.numbers_at.insert(make_pair(label,Numbers_at_request<DVM>(p,state,label)));
  }

}

template<CDVM>
void Basic_population_section<DVM>::randomise(long seed){
  // Randomise the recruitments (and anything else necessary) for projection or stochastic simulation
  DEBUG0("Basic_state::randomise");
	state.randomise(seed);
	annual_cycle->randomise(seed);
}


template<CDVM>
void Basic_population_section<DVM>::print(ostream& out){
  DEBUG1("Basic_population_section::print");
  out << "Basic model; population section\n";
  state.print(out);
  annual_cycle->print(state,out);
  // OPTIM: Changed requests.print(out) to requests.print(state, out)
  requests.print(state, out);
  results.print(state,requests,out);
}

template<CDVM>
Basic_population_section<DVM>::~Basic_population_section(){
  DEBUG1("~Basic_population_section");
  delete annual_cycle;
}


template<CDVM>
Partition<DVM>::Partition(Parameter_set<DVM>& p):partition(1,p.get_int("n_classes")) 
{
     DEBUG1("Partition::Partition");                                         
     n_cols=p.get_int("n_classes");
     col_names=p.get_vector_of_strings("classes");
     if(n_cols != col_names.size()){
               fatal("size of classes should equal n_classes");
     }
     col_names.insert(col_names.begin(),"");
     for(int i=1; i<col_names.size(); i++)
     {  
		if (valid_name_format(col_names[i])==0)
			fatal("@classes illegal partition name "+col_names[i]+" (Don't use '@','[',']',or '.')");
		if(in(col_names_indices,col_names[i]))
			fatal("@classes contain at least two classes with the same name "+col_names[i]);
		col_names_indices.insert(make_pair(col_names[i],i));
        col_indices_names.insert(make_pair(i,col_names[i]));
     }
     initialise_partition();

}

template<CDVM>
int Partition<DVM>:: valid_partition(std::string name){
    DEBUG1("Partition::valid_partition");    
    return name!="" && in(col_names,name);
}

template<CDVM>
int Partition<DVM>::valid_name_format(std::string name){
     DEBUG2("Basic_state::valid_derived_parameter_name");
	if(in(name,"[")||in(name,"]")||in(name,".")||in(name,"@"))
          return 0;
    else return 1; 
	 // Don't give a partition name to a derived_parameter	 
}

template<CDVM>
int Partition<DVM>:: valid_index(int index){
    DEBUG1("Partition::valid_index");
    return 1<=index && index<=n_cols;
}

template<CDVM>
void Partition<DVM>::initialise_partition(){
  // Empty the partition.
  DEBUG2("Partition::initialize_partition");
    partition.initialize();
}

template<CDVM>
void Partition<DVM>::average_partition(VECTOR& during, const VECTOR& before,
                                       double proportion, const std::string& method)
{
  // Used to calculate the partition partway through a mortality episode.
  // If method=="weighted_sum", 'during' becomes (proportion*partition + (1-proportion)*before),
  // or if method=="weighted_product", 'during' becomes partition^proportion * before^(1-proportion).
  DEBUG2("Partition::average_partition");
  if (proportion==1){
    during = partition;
  } else if (proportion==0){
    during = before;
  } else {
    if (method=="weighted_sum"){
        during=partition*proportion + before*(1-proportion);
    } else if (method=="weighted_product"){
        during=elem_prod(pow(partition,proportion),pow(before,1-proportion));
    } else fatal("Unknown method " + method + " in Partition::average_partition");
  }
}


template<CDVM>
void Partition<DVM>::print(ostream& out){
  DEBUG1("Partition::print");
  out << "Partition: \n";
  DOUBLE temp;
  out << "  ";
  for (int j = 1; j <= n_cols; j++){
      out << setw(9);
      out << col_names[j] << ' ';
  }
  out << '\n';
  if (partition.indexmin()!=1){
      fatal("in Partition::print_matrix, mat is wrong size");
  }
  out << "  ";
  for (int j = partition.indexmin(); j <= partition.indexmax(); j++){
      temp = partition[j];
      out << setw(9);
      out << setprecision(4);
      out << temp;
      out << ' ';
  }
  out << '\n';
}







template<CDVM>
Basic_state<DVM>::Basic_state(Parameter_set<DVM>& p,Parameter_set<DVM>& e)
  : Partition<DVM>(p)
{ 
    DEBUG1("Basic_state::Basic_state");
    string command,name;
   
    Base_parameter<DVM>* bp;
    for (int i=1; i<=p.get_command_count("base_parameter"); i++){
        command = "base_parameter[" + itos(i) + "].";
        name = p.get_string(command+"name");
		if (in(derived_parameter_names,name))
			fatal(command+"name"+name +" is the same name with one of the derived_parameters");
		else if(in(base_parameter_names,name))
			fatal(command+"name"+name +" is the same name with one of the base_parameters");
		else if(in(this->col_names,name))
			fatal(command+"name"+name +" is the same name with one of the partitons");
        if (!this->valid_name_format(name))
			fatal(command+"name"+" illegal name (Don't use '@','[',']',or '.')");
        bp = new Base_parameter<DVM>(dtos(i),name,p);
        base_parameter_names.push_back(name);
        base_parameters.insert(make_pair(name,bp));
	}
    
    Derived_parameter<DVM>* dp;
    for (int i=1; i<=p.get_command_count("derived_parameter"); i++){
        command = "derived_parameter[" + itos(i) + "].";
        name = p.get_string(command+"name");
		if (in(derived_parameter_names,name))
			fatal(command+"name"+name +" is the same name with one of the derived_parameters");
		else if(in(base_parameter_names,name))
			fatal(command+"name"+name +" is the same name with one of the base_parameters");
		else if(in(this->col_names,name))
			fatal(command+"name"+name +" is the same name with one of the partitons");
        if (!this->valid_name_format(name))
			fatal(command+"name"+" illegal name (Don't use '@','[',']',or '.')");
        dp = new Derived_parameter<DVM>(dtos(i),name,p);
        derived_parameter_names.push_back(name);
        derived_parameters.insert(make_pair(name,dp));
    }
	// Be very careful when and where to call the following three functions 
    for (int i=0; i< derived_parameter_names.size();i++){
		 derived_parameters[derived_parameter_names[i]]->export_ref_names(p,e,*this);
	}
    for (int i=0; i< derived_parameter_names.size();i++){
		 derived_parameters[derived_parameter_names[i]]->is_time_varying(derived_parameters[derived_parameter_names[i]],*this);
	}
    for (int i=0; i< derived_parameter_names.size();i++){
		 derived_parameters[derived_parameter_names[i]]->what_is_step(derived_parameters[derived_parameter_names[i]],p,*this);
	}

	 // re-arrange the order of derived_parameter_names so that dependent parameters can be updated first 
	vector<string> derived_parameter_names_ordered;
	std::list<std::string> _derived_parameter_names(derived_parameter_names.begin(),derived_parameter_names.end());
	while (_derived_parameter_names.size()>0){
		std::vector<std::string>_name(_derived_parameter_names.begin(),_derived_parameter_names.end());
		for(int i=0; i<_name.size(); i++){
			int ok=1;
			for(int j=0;j<derived_parameters[_name[i]]->ref_dps.size();j++){
				if(!in(derived_parameter_names_ordered,derived_parameters[_name[i]]->ref_dps[j]))ok=0;
			}
			if(ok){
				derived_parameter_names_ordered.push_back(_name[i]);
				_derived_parameter_names.remove(_name[i]);
			}
		}
	}
	derived_parameter_names = derived_parameter_names_ordered;

}
     
template<CDVM>
void Basic_state<DVM>::update_derived_parameters(int year,int step,Parameter_set<DVM>& p,Parameter_set<DVM>& e){
     DEBUG1("Basic_state::update_derived_parameters");
	// update year_varying || time_varying derived parameters
    for(int i=0; i<derived_parameter_names.size();i++){           
		string name=derived_parameter_names[i];
        Derived_parameter<DVM>* dp=derived_parameters[name];
		if(dp->time_varying && dp->step==step){
			string command="Derived_parameter["+dp->label+"].";
            DOUBLE value=dp->parse(year,step,p,e,*this);
			if (dp->upper_bound != NA){
				value = dp->upper_bound-posfun<DOUBLE>(dp->upper_bound-value,dp->r,dp->pen);
			}
			if (dp->lower_bound != NA){
				value = dp->lower_bound+posfun<DOUBLE>(value-dp->lower_bound,dp->r,dp->pen);
			}

			dp->set(year,value);  
		}         
	}
}

template<CDVM>
void Basic_state<DVM>::randomise(long seed){
  // Randomise the recruitments (and anything else necessary) for projection or stochastic simulation
  DEBUG0("Basic_state::randomise");
  for (int i=0; i<base_parameter_names.size(); i++){
    base_parameters[base_parameter_names[i]]->randomise(seed);
  }
}


template<CDVM>
void Basic_state<DVM>::print(ostream& out){
  DEBUG1("Basic_state::print");
  Partition<DVM>::print(out);
}     

template<CDVM>
Basic_state<DVM>::~Basic_state(){
  DEBUG1("~Basic_state");
  for(int i=0;i<base_parameter_names.size();i++)
          delete base_parameters[base_parameter_names[i]];  
  for(int i=0;i<derived_parameter_names.size();i++)
          delete derived_parameters[derived_parameter_names[i]];

}

//############################## ANNUAL CYCLE ##############################
template<CDVM>
Basic_annual_cycle<DVM>::Basic_annual_cycle(Parameter_set<DVM>& p,Basic_state<DVM>& s):
premortality_partition(1,s.n_cols),partmortality_partition(1,s.n_cols)
{
	DEBUG0("Basic_annual_cycle::Basic_annual_cycle");
	DEBUG1("annual_cycle: constructing the sequence"); 
	initial = p.get_int("initial");
	current = p.get_int("current");
	final   = p.get_int("final");
	initialisation = new Basic_initialisation_data<DVM>(p,s); 
  
	fishery_times = 0;
	n_fisheries=0;
  
	if (current < initial || final < current){
		fatal("'initial' may not be after 'current' and 'final' may not be before 'current'");}
	time_steps = p.get_int("annual_cycle.time_steps");
	transition_time = p.get_int("annual_cycle.transition_time");
	recruitment_time = p.get_int("annual_cycle.recruitment_time");
	if (!valid_step(transition_time)){
		fatal("Bad transition time of " + itos(transition_time) + " with " + itos(time_steps) + " time steps");
	}
	if (!valid_step(recruitment_time)){
		fatal("Bad recruitment time of " + itos(recruitment_time) + " with " + itos(time_steps) + " time steps");
	}  
	DEBUG1("annual_cycle: constructing selectivities"); 
	selectivity_names = p.get_vector_of_strings("selectivity_names");
	selectivity_names.insert(selectivity_names.begin(),"");
	for (int i=1; i<selectivity_names.size(); i++){
		if (selectivity_names[i]=="none") fatal("The name of a selectivity cannot be 'none' in Seabird. Please choose a different label for your selectivity.");
		selectivities[selectivity_names[i]] = new Selectivity<DVM>(p,s,selectivity_names[i]);
	}
  
	resight_p_names = p.get_command_labels("resight_p");
	resight_p_names.insert(resight_p_names.begin(),"");
	for (int i=1; i<=resight_p_names.size()-1; i++){
		if (resight_p_names[i]=="none") fatal("The name of a resight_p cannot be 'none' in Seabird. Please choose a different label for your resight_p.");
		resight_ps[resight_p_names[i]] = new Resight_p<DVM>(p,s,resight_p_names[i]);
	}

  if(p.present("annual_cycle.fishery_names")){ 
       fishery_names = p.get_vector_of_strings("annual_cycle.fishery_names");
       n_fisheries = fishery_names.size();
       fishery_names.insert(fishery_names.begin(),"");
       fishery_times = new dvector(p.get_constant_vector("annual_cycle.fishery_times"));
       if (fishery_times->size() != n_fisheries){
            fatal("annual_cycle.fishery_times is the wrong length (should be length n_fisheries)");
       }
       for (int i = 1; i<=n_fisheries; i++){
           if (!valid_step((int)((*fishery_times)[i]))){
              fatal("Bad fishery time of " + dtos((*fishery_times)[i]) + " with " + itos(time_steps) + " time steps");
           }
       }
       if(p.present("fishery_initial_mortalities")){
            if(!initialisation->initial_run){
                 fatal("Use fishery_initial_mortalities to determine proportional equilibrium state!"); 
            }                                                                                  
            dvector initial_mortalities =p.get_constant_vector("fishery_initial_mortalities");
            if(initial_mortalities.size() != n_fisheries){
                 fatal("The size of fishery_initial_mortalities not equal to the size of fishery_names!");
            } 
            if(min(initial_mortalities)<0 || max(initial_mortalities)>1){
                 fatal("The fishery_initial_mortalities not between 0 and 1");
            } 
            for(int i=1; i<= n_fisheries; i++){
                 fishery_initial_mortalities.insert(make_pair(fishery_names[i],initial_mortalities[i]));
            }                                                         
       }else{
             for(int i=1; i<= n_fisheries; i++){
                  fishery_initial_mortalities.insert(make_pair(fishery_names[i],0));
             }
       }
  }
  surv_props = new dvector(p.get_constant_vector("annual_cycle.surv_props"));
  if (fabs(sum(*surv_props)-1)>DELTA){
    fatal("surv_props should sum to 1\n");
    }
  if (surv_props->size() != time_steps){
    fatal("size of surv_props should equal time_steps");}

  midmortality_method = p.get_string("annual_cycle.midmortality_partition","weighted_sum");
  if (midmortality_method!="weighted_product" && midmortality_method!="weighted_sum"){
          fatal("annual_cycle.midmortality_partition should be either weighted_product or weighted_sum");}
  premortality_partition = s.partition;
  partmortality_partition = s.partition;

  
  DEBUG1("annual_cycle: constructing recruitmet");   
  if (0==p.get_command_count("recruitment")){
       fatal("Seabird can't find the @recruitment block");
  }else{
        recruitment = new Basic_recruitment<DVM>(p,s,recruitment_time);
  }
  DEBUG1("annual_cycle: constructing mortality"); 
  mortality.resize(time_steps+1); // +1 to allow for unused [0] element

  
  int F_this_step, M_this_step;
  for (int i=1; i<=time_steps; i++){
    F_this_step = 0;
    M_this_step = (*surv_props)[i]>0;
    for (int j=1; j<=n_fisheries; j++){
      if ((int)((*fishery_times)[j])==i){
        F_this_step = 1;
      }
    }
    if (!M_this_step && !F_this_step){
      mortality[i] = new No_mortality<DVM>(p,s,i);
    }
    else if(F_this_step)
             mortality[i] = new Basic_fisheries<DVM>(p,s,i,*surv_props,*fishery_times,fishery_names,selectivities,fishery_initial_mortalities);
         else
             mortality[i] = new Natural_only_by_element<DVM>(p,s,i,*surv_props);
  } // end of loop over time steps
  
  
  DEBUG1("annual_cycle: constructing transition"); 
  if (0==p.get_command_count("transition")){
       fatal("Seabird can't find the @transition block");
  }else{
        transition = new Basic_transition<DVM>(p,s,transition_time);
  }
   
}

template<CDVM>
Basic_annual_cycle<DVM>::~Basic_annual_cycle(){
  DEBUG1("~Basic_annual_cycle");
  
	delete transition;
	delete recruitment;
	delete initialisation; 
	for (int i=1; i<mortality.size(); i++){
		delete mortality[i];}
	delete surv_props;
	if(fishery_times!=0)
		delete fishery_times;
	if (resight_ps.size() != 0){
		for (int i=1; i<resight_p_names.size(); i++){
			delete resight_ps[resight_p_names[i]];
		}
	}
	if (selectivities.size() != 0){
		for (int i=1; i<selectivity_names.size(); i++){
			delete selectivities[selectivity_names[i]];
		}
	}

}

template<CDVM>
void Basic_annual_cycle<DVM>::randomise(long seed){
  // Randomise the recruitments (and anything else necessary) for projection or stochastic simulation
  DEBUG0("Basic_annual_cycle::randomise");
  for (int i=1; i<mortality.size(); i++){
    mortality[i]->randomise(seed);
  }
}

template<CDVM>
void Basic_annual_cycle<DVM>::do_year(Basic_state<DVM>& s,int print_state_every_step, const std::string& type, int year,
                                                        Parameter_set<DVM>& p,Parameter_set<DVM>& e,
                                                        Basic_requests<DVM>* requests, Basic_results<DVM>* results){
  // 'type' should be one of the following:
  //
  // 'normal'
  // 'proportional_equilibrium'
  //                 (You are running the model to determine the equilibrium state with
  //                    initial condition including user specifid value of incidental mortality 
  //                    for each fisery)


	DEBUG1("Basic_annual_cycle::do_year");
	// update year_varying but not time_varying derived parameters
	s.update_derived_parameters(year,-1,p,e);
	for (int step=1; step<=time_steps; step++){
		s.update_derived_parameters(year,step,p,e);
		//s.print_derived_parameters(year,step);
		if (recruitment_time==step){
			if (type == "normal"){
				recruitment->apply(s,year,p,requests,results);
			} else {
				recruitment->apply(s,year,p);
			}
      }
      if (type == "normal" ){
      // do requests for pre-mortality results
      //  (no results for equilibrium years)
      // abundance
         for (int entry=0; entry<requests->abundance.size(); entry++){
             std::string label = requests->abundance_labels[entry];
             if (in(requests->abundance[label].years,year) &&
                requests->abundance[label].step == step &&
                requests->abundance[label].proportion_mortality == 0){
                results->abundance[label][year] = requests->abundance[label].get_result(s,*this,year,1);
             }
         }
		for (int entry=0; entry<requests->numbers_at.size(); entry++){
			std::string label = requests->numbers_at_labels[entry];
			if (in(requests->numbers_at[label].years,year) &&
				requests->numbers_at[label].step == step &&
				requests->numbers_at[label].proportion_mortality == 0){
				results->numbers_at[label].insert(make_pair(year,requests->numbers_at[label].get_result(s,*this,year,1)));
			}
		}
      }      
      premortality_partition = s.partition; 
      if (type == "normal" )
         mortality[step]->apply(s,year,p,requests,results);
      else
          mortality[step]->apply(s,year,p);
      if (type == "normal" ){
      // do requests for results
      // (no results for equilibrium years)
      // abundance
      for (int entry=0; entry<requests->abundance.size(); entry++){
          std::string label = requests->abundance_labels[entry];
          if (in(requests->abundance[label].years,year) &&
             requests->abundance[label].step == step &&
             requests->abundance[label].proportion_mortality != 0){
             results->abundance[label][year] = requests->abundance[label].get_result(s,*this,year,0);
          }
      }
      // numbers_at
      for (int entry=0; entry<requests->numbers_at.size(); entry++){
        std::string label = requests->numbers_at_labels[entry];
        if (in(requests->numbers_at[label].years,year) &&
            requests->numbers_at[label].step == step &&
            requests->numbers_at[label].proportion_mortality != 0){
			results->numbers_at[label].insert(make_pair(year,requests->numbers_at[label].get_result(s,*this,year,0)));
        }
      }

    }      
    if (transition_time==step){
		if (type == "normal"){
			transition->apply(s,year,p,requests,results);
		} else {
			transition->apply(s,year,p);
		}
    }
    if (print_state_every_step){
         cout << "State at the end of step " << step;
         if (year > 0){
            cout << " in year " << year;
         }
         cout << ":\n";
         s.print(cout);
         cout << '\n';
      }
  }// finished the step
  
} // finished the year

template<CDVM>
void Basic_annual_cycle<DVM>::print(Basic_state<DVM>& s, ostream& out){
	DEBUG1("Basic_annual_cycle::print");
	out << "Initial year : " << initial << "\nCurrent year : " << current << "\nFinal year : " << final << '\n';
	out << "Annual cycle:\n";
	int number;
	for (int i = 1; i<=time_steps; i++){
		out << "Step " << i << ":\n";
		if (recruitment_time==i){
			out << "  Recruitment\n";
		} 
		if ((*surv_props)[i]>0){
			out << "  Natural survival rate: " << (*surv_props)[i] << " of a year's M\n";
		}
		if(fishery_times!=0){
			if (in(*fishery_times,i)){
				for (int j=1; j<=n_fisheries; j++){
					if ((int)((*fishery_times)[j])==i){
						if (n_fisheries>1){
							out << "  Fishery " << fishery_names[j] << " ";
						} else {
							out << "  Fishery ";
						}
						out << '\n';
					}
				}
			}
		}
	if (transition_time==i){
		out << "  transition\n";
	} 

	}

	out << "Recruitment:\n";
	recruitment->print(s,out);
	for (int i=1;i<=time_steps;i++){
        out << "Mortality in time step " << itos(i) << ":\n";
        mortality[i]->print(s,out);
	}
	out << "Transition:\n";
	for (int i=0;i<s.base_parameter_names.size();i++){
		s.base_parameters[s.base_parameter_names[i]]->print(out);
	}
	out<<" Derived_parameters:\n";
	for (int i=0;i<s.derived_parameter_names.size();i++){
		s.derived_parameters[s.derived_parameter_names[i]]->print(out);
	}

	out << "Selectivities:\n";
	for (int i=1;i<selectivity_names.size();i++){
		selectivities[selectivity_names[i]]->print(out);}
	out << '\n';

	out << "Resighting probabilities:\n";
	for (int i=1;i<resight_p_names.size();i++){
		resight_ps[resight_p_names[i]]->print(out);}
	out << '\n';

	out << "Data used in calculating the initial state\n";
		initialisation->print(s,out);

}

template<CDVM>
int Basic_annual_cycle<DVM>::valid_step(int step){
    DEBUG2("Basic_annual_cycle::valid_fishery");
    return (step>=1 && step<=time_steps);
};

template<CDVM>
int Basic_annual_cycle<DVM>::valid_fishery(std::string fishery){
    DEBUG2("Basic_annual_cycle::valid_fishery");
    int ok=0;
    for (int i=1; i<=n_fisheries; i++){
      if (fishery_names[i]==fishery) ok=1;
    }
    return ok;
};

template<CDVM>
int Basic_annual_cycle<DVM>::valid_selectivity(std::string selectivity){
    DEBUG2("Basic_annual_cycle::valid_selectivity");
    int ok=0;
    for (int i=1; i<selectivity_names.size(); i++){
      if (selectivity_names[i]==selectivity) ok=1;
    }
    return ok;
};

template<CDVM>
int Basic_annual_cycle<DVM>::valid_resight_p(std::string resight_p){
    DEBUG2("Basic_annual_cycle::resight_p");
    int ok=0;
    for (int i=1; i<resight_p_names.size(); i++){
      if (resight_p_names[i]==resight_p) ok=1;
    }
    return ok;
};


template<CDVM>
Base_parameter<DVM>::Base_parameter(std::string _label,std::string _name,Parameter_set<DVM>& p){
    DEBUG1("Base_parameter::Base_parameter"); 
    label = _label;
    name = _name;                             
    int initial=p.get_int("initial"); 
    int current=p.get_int("current");     
    int final=p.get_int("final");                     
    std::string command = "base_parameter["+label+"].";
    VECTOR parvalues(p.get_estimable_vector(command+"values"));
    dvector default_year_blocks(1);
    default_year_blocks[1]=initial;    
    model_year_blocks = new dvector(p.get_constant_vector(command+"year_blocks",default_year_blocks));  
    if(parvalues.size()!=model_year_blocks->size()){
        fatal("The size of values should equal to the size of year_blocks for base_parameter "+name);
    }
    if((*model_year_blocks)[1]!=initial){
        fatal("The first year in year_blocks of base parameter "+name+" should equal to initial!");
    }
    if((*model_year_blocks)[model_year_blocks->size()]>current){
        fatal("The last year in year_blocks of base parameter "+name+" should less or equal current!");
    }
    for (int i=2; i<= model_year_blocks->size();i++){
        if ((*model_year_blocks)[i-1]>=(*model_year_blocks)[i]){
            fatal("The year_blocks of base parameter "+name+" should be in accending sequence!");
        }
    }                   
    std::string randomisation_method = p.get_string(command+"randomisation_method","fixed");
    //future base parameters values: 
    // "empirical": change from year to year, error if the base paramter is not time-varying in model years
    // "lognormal": change from year to year
    // "specifed":  take a new value through the future years or change from year to year
    // "fixed": take a (new) value from a past year block                                
    future_year_blocks=0;
	if(final > current){
        if (randomisation_method=="empirical"){  
            dvector year_block_range(1,2);
            dvector index_range(1,2);
            if (p.present(command + "year_block_range")){
                if(p.get_constant_vector(command + "year_block_range").size()!=2)
                    fatal("In " + command + "year_block_range, you must supply exactly 2 values\n");
                year_block_range = p.get_constant_vector(command + "year_block_range");
            } else {
                year_block_range[1] = (*model_year_blocks)[model_year_blocks->indexmin()];
                year_block_range[2] = (*model_year_blocks)[model_year_blocks->indexmax()];;
            }
            if(!in(*model_year_blocks,year_block_range[1]) || !in(*model_year_blocks,year_block_range[2]))
                fatal("In " + command + "year_block_range, the values must one of the year_block \n");
            if(year_block_range[1] > year_block_range[2])
                fatal("In " + command + "year_block_range, the values must be in increasing order\n");
            index_range[1] = block_search(*model_year_blocks,year_block_range[1]);
            index_range[2] = block_search(*model_year_blocks,year_block_range[2]);
            first_random_year_block = p.get_int(command+"first_random_year_block",current+1);
			if (!in(*model_year_blocks,first_random_year_block) && !(first_random_year_block >= current+1 && first_random_year_block <= final))
					fatal("first_random_year_block must be one of the year_block or in the range between " + itos(current+1)+ " and "+itos(final));
			int last_model_year_block = (*model_year_blocks)[model_year_blocks->size()];
			
			if(model_year_blocks->size() !=1 && !(year_block_range[1]==last_model_year_block && year_block_range[2]==last_model_year_block)){
			// if the parameter is not time varying or the sample range is simply the last model_year_block
			// there is no need for the future_year_block or randomisation
				
				if (in(*model_year_blocks,first_random_year_block)){
					if(year_block_range[1] == year_block_range[2]){
						future_year_blocks = new dvector(1,1);
					} else {
						future_year_blocks = new dvector(1, final-current);
					}
					for (int i=1; i<= future_year_blocks->size();i++){
						(*future_year_blocks)[i]=current+i;
					}
				} else if (first_random_year_block >= current+1 && first_random_year_block <= final){
					
					if(year_block_range[1] == year_block_range[2]){
						future_year_blocks = new dvector(1,1);
					} else {
						future_year_blocks = new dvector(1, final-first_random_year_block+1);
					}
					
					for (int i=1; i<= future_year_blocks->size();i++){
						(*future_year_blocks)[i]=first_random_year_block+i-1;
					}
					
				}			
			}
			randomise_bp = new Empirical_randomiser<DVM>(p,command,"base_parameter",parvalues,index_range);
        } else if (randomisation_method=="average"){  
            dvector year_block_range(1,2);
            dvector index_range(1,2);
            if (p.present(command + "year_block_range")){
                if(p.get_constant_vector(command + "year_block_range").size()!=2)
                    fatal("In " + command + "year_block_range, you must supply exactly 2 values\n");
                year_block_range = p.get_constant_vector(command + "year_block_range");
            } else {
                year_block_range[1] = (*model_year_blocks)[model_year_blocks->indexmin()];
                year_block_range[2] = (*model_year_blocks)[model_year_blocks->indexmax()];;
            }
            if(!in(*model_year_blocks,year_block_range[1]) || !in(*model_year_blocks,year_block_range[2]))
                fatal("In " + command + "year_block_range, the values must one of the year_block \n");
            if(year_block_range[1] > year_block_range[2])
                fatal("In " + command + "year_block_range, the values must be in increasing order\n");
            index_range[1] = block_search(*model_year_blocks,year_block_range[1]);
            index_range[2] = block_search(*model_year_blocks,year_block_range[2]);
            first_random_year_block = p.get_int(command+"first_random_year_block",current+1);
			if (!in(*model_year_blocks,first_random_year_block) && !(first_random_year_block >= current+1 && first_random_year_block <= final))
					fatal("first_random_year_block must be one of the year_block or in the range between " + itos(current+1)+ " and "+itos(final));
			int last_model_year_block = (*model_year_blocks)[model_year_blocks->size()];
			
			if(model_year_blocks->size() !=1 && !(year_block_range[1]==last_model_year_block && year_block_range[2]==last_model_year_block)){
			// if the parameter is not time varying or the sample range is simply the last model_year_block
			// there is no need for the future_year_block or randomisation
				
				if (in(*model_year_blocks,first_random_year_block)){
					if(year_block_range[1] == year_block_range[2]){
						future_year_blocks = new dvector(1,1);
					} else {
						future_year_blocks = new dvector(1, final-current);
					}
					for (int i=1; i<= future_year_blocks->size();i++){
						(*future_year_blocks)[i]=current+i;
					}
				} else if (first_random_year_block >= current+1 && first_random_year_block <= final){
					
					if(year_block_range[1] == year_block_range[2]){
						future_year_blocks = new dvector(1,1);
					} else {
						future_year_blocks = new dvector(1, final-first_random_year_block+1);
					}
					
					for (int i=1; i<= future_year_blocks->size();i++){
						(*future_year_blocks)[i]=first_random_year_block+i-1;
					}
					
				}			
			}
			randomise_bp = new Average_randomiser<DVM>(p,command,"base_parameter",parvalues,index_range);
        } else if (randomisation_method=="lognormal"){
            first_random_year_block = p.get_int(command+"first_random_year_block",current+1);
            if (in(*model_year_blocks,first_random_year_block)){
                future_year_blocks = new dvector(1, final-current);
                for (int i=1; i<= future_year_blocks->size();i++){
                    (*future_year_blocks)[i]=current+i;
                }
            } else if (first_random_year_block >= current+1 && first_random_year_block <= final){
                future_year_blocks = new dvector(1, final-first_random_year_block+1);
                for (int i=1; i<= future_year_blocks->size();i++){
                    (*future_year_blocks)[i]=first_random_year_block+i-1;
                }
            } else {fatal("first_random_year_block must be one of the year_block or in the range between " + itos(current+1)+ " and "+itos(final));}
            randomise_bp = new Lognormal_randomiser<DVM>(p,command,"base_parameter");
		} else if (randomisation_method=="normal"){
            first_random_year_block = p.get_int(command+"first_random_year_block",current+1);
            if (in(*model_year_blocks,first_random_year_block)){
                future_year_blocks = new dvector(1, final-current);
                for (int i=1; i<= future_year_blocks->size();i++){
                    (*future_year_blocks)[i]=current+i;
                }
            } else if (first_random_year_block >= current+1 && first_random_year_block <= final){
                future_year_blocks = new dvector(1, final-first_random_year_block+1);
                for (int i=1; i<= future_year_blocks->size();i++){
                    (*future_year_blocks)[i]=first_random_year_block+i-1;
                }
            } else {fatal("first_random_year_block must be one of the year_block or in the range between " + itos(current+1)+ " and "+itos(final));}
            randomise_bp = new Normal_randomiser<DVM>(p,command,"base_parameter");
		} else if (randomisation_method=="specified"){
			first_random_year_block = p.get_int(command+"first_random_year_block",current+1);
			if(first_random_year_block != current+1)
               fatal(command+"first_random_year_block should be current+1 for randomisation_method 'specified'");
           dvector future_values=p.get_constant_vector(command+"future_values");
           if (future_values.size()== final-current){
               future_year_blocks = new dvector(1, final-current);  
               for (int i=1; i<= future_year_blocks->size();i++){
                   (*future_year_blocks)[i]=current+i;
               }          
           } else if (future_values.size()== 1){
               future_year_blocks = new dvector(1,1);
               (*future_year_blocks)[1]=current+1;   
           } else {fatal(command+"future_values should be of length final-current or 1 for base parameter "+name);}  
		   randomise_bp = new Specified_randomiser<DVM>(p,command,"base_parameter",future_values);
		} else if (randomisation_method=="fixed"){
			first_random_year_block = p.get_int(command+"first_random_year_block",current+1);
			if(first_random_year_block != current+1)
               fatal(command+"first_random_year_block should be current+1 for randomisation_method 'specified'");   
			int last_model_year_block = (*model_year_blocks)[model_year_blocks->size()];
			int fixed_year_block = p.get_constant(command+"fixed_year_block",last_model_year_block);
			int fixed_index = block_search(*model_year_blocks,fixed_year_block);
            if (!in(*model_year_blocks, fixed_year_block)){
				fatal(command+"fixed_year_block is not one of the year_blocks for base paramter ");
             }
			if (fixed_year_block != last_model_year_block){
				future_year_blocks = new dvector(1,1);
				(*future_year_blocks)[1]=current+1;
				
			} 
			randomise_bp = new Fixed_randomiser<DVM>(p,command,"base_parameter",parvalues,fixed_index);
		}
        else {fatal(command+"randomisation_method has to be one of 'empirical','lognormal','specified', or 'fixed' for base parameter "+name);
        }
	} else {
		randomise_bp = 0;
	}
    if (future_year_blocks==0){
        year_blocks = new dvector(1,model_year_blocks->size());
        values = new VECTOR(1,model_year_blocks->size());
    } else {
        year_blocks = new dvector(1,model_year_blocks->size()+future_year_blocks->size());   
        values = new VECTOR(1,model_year_blocks->size()+future_year_blocks->size());   
	}
    for(int i=1;i<= year_blocks->size();i++){
        if (i<= model_year_blocks->size()){
            (*year_blocks)[i] = (*model_year_blocks)[i];
            (*values)[i] = parvalues[i];
        } else {
            (*year_blocks)[i] = (*future_year_blocks)[i-model_year_blocks->size()];
        }
    }
  	time_varying = year_blocks->size()>1;
}
     


int block_search(dvector& blocks,int block){
    // Assume blocks has been sorted in accending order
    if(block < blocks[blocks.indexmin()])
             return blocks.indexmin();
    for(int i=blocks.indexmin()+1;i<=blocks.indexmax();i++){
          if((blocks[i-1]<=block)&&(block <blocks[i])){
               return i-1;
          }
     }
    return  blocks.indexmax();
}
     
template<CDVM>
DOUBLE Base_parameter<DVM>::get(int year){
     DEBUG2("Base_parameter::get"); 
     int block=block_search(*year_blocks,year);            
     return (*values)[block];
}

template<CDVM>
void Base_parameter<DVM>::set(VECTOR _values){
     DEBUG2("Base_parameter::put"); 
	 for(int i=1;i<=_values.size();i++){
		(*values)[i] = _values[i];
	 }

	 if(randomise_bp !=0) randomise_bp->set(_values);


}

template<CDVM>
void Base_parameter<DVM>::randomise(long seed){

	int first_random_index =block_search(*year_blocks,first_random_year_block);
     randomise_bp->apply(*values,first_random_index,seed);
		

}

template<CDVM>
void Base_parameter<DVM>::print(ostream& out){
	DEBUG1("Base_parameter::print");
	out<<"name: "<<name<<"\t";
	out<<"no.year_blocks(including projection): "<< year_blocks->size() <<"\t";
	out<<"\n";
}


template<CDVM>
Base_parameter<DVM>::~Base_parameter(){
     DEBUG2("Base_parameter::~Base_parameter"); 
     if(values !=0) delete values;
     if(year_blocks !=0) delete year_blocks;
	 if(model_year_blocks !=0) delete model_year_blocks;
	 if(future_year_blocks != 0) delete future_year_blocks;
	 if(randomise_bp !=0) delete randomise_bp;
}

template<CDVM>
Derived_parameter<DVM>::Derived_parameter(std::string _label,std::string _name,Parameter_set<DVM>& p)
{
	DEBUG1("Derived_parameter::Derived_parameter");                                                 
    label = _label;
    name = _name;     
    values = 0;

    command = "derived_parameter["+label+"].";
    formula=p.get_string(command+"formula");

    lower_bound = p.present(command+"lower_bound")? p.get_constant(command+"lower_bound") : NA;
    upper_bound = p.present(command+"upper_bound")? p.get_constant(command+"upper_bound") : NA;      
    if (lower_bound!=NA && upper_bound != NA && lower_bound > upper_bound)
		fatal("The upper bound is lower than the lower_bound of derived_parameter " + name);                              
    double r = 2e-4;
    if (p.present(command+"r"))
		r = p.get_constant(command+"r"); 
    else if (lower_bound!=NA && upper_bound != NA)
		r= 2e-4*(upper_bound-lower_bound)/2;
    if(r<=0 || (lower_bound!=NA && upper_bound != NA && r>= (upper_bound-lower_bound)/2))
		fatal(command+"r should be a small positive number");         
    pen = 0; 
}


template<CDVM>
void Derived_parameter<DVM>::export_ref_names(Parameter_set<DVM>& p,Parameter_set<DVM>& e,Basic_state<DVM>& s)
{
	DEBUG1("derived_parameter::export_ref_names"); 
	ref_names = std::vector<std::string>();
	ref_partitions = std::vector<std::string>();;			
    ref_sps = std::vector<std::string>();;					
	ref_bps = std::vector<std::string>();;					
	ref_dps = std::vector<std::string>();;					
	ref_offsets = std::vector<int>();;						
	ref_dps_offsets = std::vector<std::string>();;			
	ref_sps_partypes = std::vector<std::string>();;		

	Parser<DOUBLE> parser(formula);                                
    try{
		ref_names=parser.ExportNames();
    }
    catch (std::exception & e){
		cerr<<"Parser exception: " << e.what ();
        fatal(" in"+name);
	}

	for(int i=0;i<ref_names.size();i++){		
		string sp_partype,bp_partype,label,ref_name,ref_offset,ref_rest;
        decompose(ref_names[i],ref_name,ref_offset,ref_rest);
		sp_partype = check_sysparname(ref_names[i], p, e, ""); 
		bp_partype = check_userparname(ref_names[i], p, "", label);
		if(s.valid_partition(ref_names[i])){
			ref_partitions.push_back(ref_names[i]);
		} else if(sp_partype=="estimable" || sp_partype=="constant" || sp_partype=="int"){
			ref_sps.push_back(ref_names[i]);
			ref_sps_partypes.push_back(sp_partype);
		} else if(bp_partype=="estimable_vector"){
			if(ref_offset !="" && ref_rest ==""){ //base_parameter is referred to as "base_parameter[i].name"
				ref_bps.push_back(p.get_string(ref_names[i]));
			} else {
				ref_bps.push_back(ref_names[i]);
			}
		} else if(in(s.derived_parameter_names,ref_names[i])){
			ref_dps.push_back(ref_name);
			ref_offsets.push_back(0);
			ref_dps_offsets.push_back(ref_names[i]);
		} else if(in(s.derived_parameter_names,ref_name)){
			if(ref_rest!="")
				fatal(command +"formula contains derived_parameter "+ref_name+", which has an unrecognised part "+ref_rest);
			int offset=try_stoi(ref_offset);
			if(offset==NA|| offset>0)
				fatal(command +"formula contains derived_parameter "+ref_name+", which appears to have an inappropriate offset "+ref_offset);
			ref_dps.push_back(ref_name); // Be careful, the parser knows nothing about name!
			ref_offsets.push_back(offset);
			ref_dps_offsets.push_back(ref_names[i]);
		} else {
			if(s.valid_partition(ref_name))
				fatal(command+"formula contains "+ref_names[i]+", you probably have used a offset to a partition name");
			if(in(s.base_parameter_names,ref_name))
				fatal(command+"formula contains "+ref_names[i]+", you probably have used a offset to a base_parameter");
			fatal(command+"formula contains "+ref_names[i]+", which is not a system/base/derived parameter or a partition");
		}
	}
}


template<CDVM>
void Derived_parameter<DVM>::initialise(int from,int to,Parameter_set<DVM>& p,Parameter_set<DVM>& e,Basic_state<DVM>& s){
     DEBUG1("derived_parameter::initialise"); 
    if(values!=0)
        delete values;
	// reset the penality function to zero  
	pen=0;
	if(time_varying){
		values = new VECTOR(from,to);
		for(int i=from; i<=to; i++)
          (*values)[i]=NA; // to be evaluated within every annual cycle	 
	 } else {
		values = new VECTOR(1,1);
		DOUBLE value=this->parse(from,step,p,e,s);
        if (this->upper_bound != NA)
			value = this->upper_bound-posfun<DOUBLE>(this->upper_bound-value,this->r,this->pen);
        if (this->lower_bound != NA)
            value = this->lower_bound+posfun<DOUBLE>(value-this->lower_bound,this->r,this->pen);
        this->set(from,value);  
	 }         
}
template<CDVM>
DOUBLE Derived_parameter<DVM>::parse(int year,int step,Parameter_set<DVM>& p,Parameter_set<DVM>& e,Basic_state<DVM>& s){
	DOUBLE value; 
    Parser<DOUBLE> parser(formula); 
	for(int i=0;i<ref_partitions.size();i++){
		parser[ref_partitions[i]] = s.partition[s.col_names_indices[ref_partitions[i]]];
	}
	for(int i=0;i<ref_sps.size();i++){
		if(ref_sps_partypes[i]=="estimable"){
			if (p.present(ref_sps[i])) 
				parser[ref_sps[i]] = p.get_estimable(ref_sps[i]);
            else                        
				parser[ref_sps[i]] = e.get_estimable(ref_sps[i]);
		}
		if(ref_sps_partypes[i]=="constant"){
			if (p.present(ref_sps[i])) 
				parser[ref_sps[i]] = p.get_constant(ref_sps[i]);
            else                        
				parser[ref_sps[i]] = e.get_constant(ref_sps[i]);
		}
		if(ref_sps_partypes[i]=="int"){
			if (p.present(ref_sps[i])) 
				parser[ref_sps[i]] = p.get_int(ref_sps[i]);
            else                        
				parser[ref_sps[i]] = e.get_int(ref_sps[i]);
		}
	}
	for(int i=0;i<ref_bps.size();i++){
		parser[ref_bps[i]] = s.base_parameters[ref_bps[i]]->get(year);
	}
	for(int i=0;i<ref_dps.size();i++){
		parser[ref_dps_offsets[i]] = s.derived_parameters[ref_dps[i]]->get(year,step,ref_offsets[i]);
	}
	//sanity check in case
	for(int i=0;i< ref_names.size();i++){
		if(parser[ref_names[i]]==NA){
			fatal("derived_parameter["+label+"].formula,depend on " + ref_names[i]+ ", which is evaluated to be NA in year "+dtos(year)+" and step "+dtos(step)); 
		}
	}
    try{
        value = parser.Evaluate();
    }
    catch (std::exception & e){
       cerr<<"Parser exception: " << e.what ();
       fatal(name+"(derived_parameter["+label+"].formula)");
    } 
	return value;
}

template<CDVM>
void Derived_parameter<DVM>::set(int year,DOUBLE value){
     DEBUG2("derived_parameter::set"); 
	 if(time_varying){
		 if(values->indexmin()>year || values->indexmax()<year){
			fatal("year "+dtos(year)+" is not inbetween the index boundary: "+ dtos(values->indexmin())+ " and "  +dtos(values->indexmax())+" when setting derived_parameter "+name);
		 } 
		 (*values)[year]= value;
	 } else {
		(*values)[1]= value;
	 }
}

template<CDVM>
DOUBLE Derived_parameter<DVM>::get(int year, int step,int offset){
	// year & step indicate the time the parameter is used, it should be checked agaist the step of the derived_parameter
	// offset is a negative integer used to offset the index of a derived parameter to refer to value of a previous year; 
	// If the resulting year is out of boundary, the value in the first year (value->indexmin()) is used instead
	DEBUG2("derived_parameter::get"); 
	if(time_varying){
		if(values->indexmin()>year || values->indexmax()<year){
			fatal("year "+dtos(year)+" is not inbetween the index boundary: "+ dtos(values->indexmin())+ " and "  +dtos(values->indexmax())+" when retrieving derived_parameter "
				   +name+" (are you trying to initialise the partion with time_varying derived_parameter?)");
		} 
		if(step!=-1 && this->step != -1 && step < this->step){
			fatal("derived_parameter "+name+" has a step of "+itos(step)+", but it appears to be retrieved at step "+itos(step));
		}
		return (*values)[max(year+offset,values->indexmin())];
	 } else {
		 return (*values)[1];
	 }
}

template<CDVM>
int Derived_parameter<DVM>::is_time_varying(Derived_parameter<DVM>* root,Basic_state<DVM>& s){
	DEBUG1("derived_parameter::is_year_varying"); 
	// A derived_parameter is (recursively) year_varying if it is a function of partition(s), time_varying 
	// base_parameter(s), or year_varying derived_parameter(s)
	if(ref_partitions.size()>0){
		 time_varying=1;
		 return time_varying;
	}
	for(int i=0;i<ref_bps.size();i++){
		if(s.base_parameters[ref_bps[i]]->time_varying){
			time_varying=1;
			return time_varying;
		}
	}
	for(int i=0;i<ref_dps.size();i++){
		if(s.derived_parameters[ref_dps[i]]==root)
			fatal("recursive definitions found in the definition derived_parameter "+root->name);
		if(s.derived_parameters[ref_dps[i]]->is_time_varying(root,s)){
			time_varying=1;
			return time_varying;
		}
	}
	time_varying=0;
	return time_varying;
}



template<CDVM>
int Derived_parameter<DVM>::what_is_step(Derived_parameter<DVM>* root,Parameter_set<DVM>& p,Basic_state<DVM>& s){
	//determine step of a derived_parameter
	int supplied_step=-1;
	if(p.present(command+"step")){
		supplied_step = p.get_constant(command+"step");
		if(!(supplied_step>=1 && supplied_step<=p.get_constant("annual_cycle.time_steps"))){
			fatal(command+"step, time step provided should be between 1 and annual_cycle.time_steps for "+ name);
		}
	}
	step=-1;
	for(int i=0;i<ref_dps.size();i++){
		if(s.derived_parameters[ref_dps[i]]==root)
			fatal("recursive definitions for derived_parameter "+root->name);
		int _timstep = s.derived_parameters[ref_dps[i]]->what_is_step(root,p,s);
		step = (_timstep > step)? _timstep:step;
	}
	if(ref_partitions.size() > 0){
		if(supplied_step > 0){
			if (supplied_step < step){
				fatal(command+"step, time step should be equal to or greater than "+itos(step)+" for "+name);
			} else {
				step = supplied_step;
				return (supplied_step);
			}
		} else if (step>0){
			return step;
		} else {
			fatal (command+"step, time step required for "+ name);
		}
	} else {
		if(supplied_step > 0){
			if(step == -1){
				fatal(command+"step, time step not required for "+ name);
			} else if (supplied_step != step){
				fatal(command+"step,time step should be equal to "+itos(step)+" for "+name);
			} else {
				return step;
			}
		} else {
			return step;
		}
	}
}

template<CDVM>
void Derived_parameter<DVM>::print(ostream& out){
	DEBUG1("Derived_parameter::print");
	out<<"name: "<<name<<"\t";
	out<<"step: "<<step<<"\t";
	out<<"\n";
}

template<CDVM>
Derived_parameter<DVM>::~Derived_parameter(){
    DEBUG1("derived_parameter::~derived_parameter");
    if(values!=0)
        delete values;
}

//############################## REQUESTS AND RESULTS ##############################
template<CDVM>
Abundance_request<DVM>::Abundance_request(Parameter_set<DVM>& p, Basic_state<DVM>& s,
                                          const std::string& label)
  : command("abundance[" + label + "].")
  , years(p.get_constant_vector(command+"years")){
  // Construct the abundance_request from the Parameter_set.
  DEBUG2("Abundance_request::Abundance_request");
  step = p.get_int(command + "step");
  proportion_mortality = p.get_constant(command + "proportion_mortality",0.5);
  selectivity_name = p.get_string(command + "selectivity","none");
  if (years.size() > 1){ // check that years are in increasing order
    for (int i=2; i<=years.indexmax(); i++){
      if (years[i] <= years[i-1]){
        fatal("Years should be increasing in abundance request " + label);
      }
    }
  }
  years.shift(0);
}

template<CDVM>
DOUBLE Abundance_request<DVM>::get_result(Basic_state<DVM>& s, Basic_annual_cycle<DVM>& a,
                                          int year, int before_mortality){
  if (!(proportion_mortality == 1 || (proportion_mortality == 0 && before_mortality))){
    // we need to back-calculate the partition partway through mortality
    s.average_partition(a.partmortality_partition,a.premortality_partition,
                        proportion_mortality,a.midmortality_method);
  } else {
    // we can just use the current partition
    a.partmortality_partition = s.partition;
  }
  DOUBLE abundance;
  if (selectivity_name != "none" && !a.valid_selectivity(selectivity_name)){
          fatal("Selectivity not recognised: " + selectivity_name + " in abundance request");}
  if (selectivity_name != "none"){
      abundance = a.partmortality_partition*(a.selectivities[selectivity_name]->get_selectivity_at_class(s,year,step));
  }else{
      abundance = sum(a.partmortality_partition);
  }
  
  return abundance;
}

template<CDVM>
void Abundance_request<DVM>::print(Basic_state<DVM>& s, ostream& out){
  DEBUG2("Abundance_request::print");
  out << " in years " << years;
  out << "in time step " << step << ", after proportion " << proportion_mortality << " of the mortality";
  if (selectivity_name != "none"){
    out << ", applying selectivity ogive " << selectivity_name;
  }  
}



template<CDVM>
Numbers_at_request<DVM>::Numbers_at_request(Parameter_set<DVM>& p, Basic_state<DVM>& s,
                                            const std::string& label)
  : command("numbers_at[" + label + "].")
  , years(p.get_constant_vector(command+"years")){
  // Construct the abundance_request from the Parameter_set.
  DEBUG2("Numbers_at_request::Numbers_at_request");
  step = p.get_int(command + "step");
  proportion_mortality = p.get_constant(command + "proportion_mortality",0.5);
  selectivity_name = p.get_string(command + "selectivity","none");
  if (years.size() > 1){ // check that years are in increasing order
    for (int i=2; i<=years.indexmax(); i++){
      if (years[i] <= years[i-1]){
        fatal("Years should be increasing in abundance request " + label);
      }
    }
  }
  years.shift(0);

}

template<CDVM>
VECTOR Numbers_at_request<DVM>::get_result(Basic_state<DVM>& s, Basic_annual_cycle<DVM>& a,
                                           int year, int before_mortality){
  // Called by do_year to calculate and return the numbers-at.
  // This can be called either before or after mortality,
 
  if (!(proportion_mortality == 1 || (proportion_mortality == 0 && before_mortality))){
    // we need to back-calculate the partition partway through mortality
    s.average_partition(a.partmortality_partition,a.premortality_partition,
                        proportion_mortality,a.midmortality_method);
  } else {
    // we can just use the current partition
    a.partmortality_partition = s.partition;
  }
  VECTOR numbers_at(1,s.n_cols);
  if (selectivity_name != "none" && !a.valid_selectivity(selectivity_name)){
          fatal("Selectivity not recognised: " + selectivity_name + " in abundance request");}
  if (selectivity_name != "none"){
      numbers_at = elem_prod(a.partmortality_partition,a.selectivities[selectivity_name]->get_selectivity_at_class(s,year,step));
  }else{
      numbers_at = a.partmortality_partition;
  }
  return numbers_at;
}


template<CDVM>
void Numbers_at_request<DVM>::print(Basic_state<DVM>& s, ostream& out){
  DEBUG2("Numbers_at_request::print");
  out << " in years " << years;
  out << "in time step " << step << ", after proportion " << proportion_mortality << " of the mortality";
  if (selectivity_name != "none"){
    out << ", applying selectivity ogive " << selectivity_name;
  }  

}


template<CDVM>
void Basic_requests<DVM>::print(Basic_state<DVM>& s, ostream& out){
  DEBUG1("Basic_requests::print");
  out << "Requests: \n";
  if (actual_catches)
    out << "  Record actual bycatches\n";
   if (fishing_pressure)
    out << "  Record fishing pressures\n";   
  if (lambda)
    out << "  Record labmda\n";
  if (total_survival_at_class)
    out << "  Record total survival_at_class(natural and fishing mortality) \n";

  out << '\n';
  
  if (abundance.size() > 0){
    for (int i=0; i<abundance_labels.size(); i++){
      std::string label = abundance_labels[i];
      out << "  Record " << label << ": ";
      abundance[label].print(s,out);
      out << ".\n";
    }
  }
   if (numbers_at.size() > 0){
    for (int i=0; i<numbers_at_labels.size(); i++){
      std::string label = numbers_at_labels[i];
      out << "  Record " << label << ": ";
      numbers_at[label].print(s,out);
      out << ".\n";
    }
  }
 
}

template<CDVM>
Basic_requests<DVM>::~Basic_requests(){
  DEBUG1("~Basic_requests");
}

template<CDVM>
Basic_requests<DVM>::Basic_requests(Parameter_set<DVM>& p){
  // Construct the components of Basic_requests - so far there are none which need construction.
  // The Basic_requests will be filled in later by Basic_population_section::set_requests.
  DEBUG1("Basic_requests::Basic_requests");
}

template<CDVM>
void Basic_results<DVM>::print(Basic_state<DVM>& s, Basic_requests<DVM>& requests, ostream& out){
	DEBUG1("Basic_results::print");
	out << "Results: \n";
	if (requests.actual_catches){
		out << "  actual_catches " << actual_catches << '\n';
	}
	if (requests.fishing_pressure){
		out << "  fishing pressure " << fishing_pressure << '\n';
	}  
	if (fishing_pressure_limit_exceeded){
		out << "  A fishing pressure limit was exceeded.\n\n";
	} else {
		out << "  No fishing pressure limit was exceeded.\n\n";
	}
	if (requests.lambda){
		out << "  lambda " << lambda << "\n\n";
	}  
	
	if(requests.total_survival_at_class){
		out << " survival at classes:\n";
		out<< setprecision(6);
		typedef typename std::map<int,std::map<int,VECTOR > >::const_iterator MAP_I;
		typedef typename std::map<int,VECTOR>::const_iterator MAP_J; 
		for (MAP_I MAP_i=total_survival_at_class.begin(); MAP_i!=total_survival_at_class.end(); ++MAP_i){
			out << "year " <<MAP_i->first<<"\n";
			for (MAP_J MAP_j=MAP_i->second.begin(); MAP_j!=MAP_i->second.end(); ++MAP_j){
				out <<"step "<< MAP_j->first<<"\n";
				out << MAP_j->second;
				cout << "\n";
			}
			out << "\n";
		}
		out << "\n";
	}	
	

  out<< setprecision(6);
  if (abundance.size() > 0){
    for (int i=0; i<abundance.size(); i++){
      std::string label = requests.abundance_labels[i];
      out << "  " <<  label << ": ";
      requests.abundance[label].print(s,out);
      out << " : " << abundance[label] << "\n";
      out << '\n';
    }
  }
   if (numbers_at.size() > 0){
    for (int i=0; i<numbers_at.size(); i++){
      std::string label = requests.numbers_at_labels[i];
      out << "  " <<  label << ": ";
      requests.numbers_at[label].print(s,out);
      out << " is:\n\n";
      out << numbers_at[label] << '\n';
    }
   }
 
}

template<CDVM>
void Basic_results<DVM>::empty(){
  // Zero all the components of the results object.
  actual_catches = std::map<int,std::map<std::string,DOUBLE> >();
  specified_catches = std::map<int,std::map<std::string,DOUBLE> >();
  fishing_pressure = std::map<int,std::map<std::string,DOUBLE> >();
  fishing_pressure_limit_exceeded = 0;
  total_survival_at_class = std::map<int,std::map<int,VECTOR> >();
  abundance = std::map<std::string,std::map<int,DOUBLE> >();
  numbers_at = std::map<std::string,std::map<int,VECTOR> >();

}


template<CDVM>
Basic_results<DVM>::Basic_results(Parameter_set<DVM>& p){
  // Construct the components of Basic_results.
  // Not much to do - just allocate some vectors and matrices.
  DEBUG1("Basic_results::Basic_results");
}

template<CDVM>
Basic_results<DVM>::~Basic_results(){
  DEBUG1("~Basic_results");

}
//############################## END OF POPULATION SECTION.cpp ##############################


template class Basic_population_section<double, dvector, dmatrix>;
template class Basic_annual_cycle<double, dvector, dmatrix>;
template class Basic_state<double, dvector, dmatrix>;
template class Partition<double, dvector, dmatrix>;
template class Base_parameter<double, dvector, dmatrix>;
template class Derived_parameter<double, dvector, dmatrix>;

template class Basic_population_section<dvariable, dvv, dvm>;
template class Basic_annual_cycle<dvariable, dvv, dvm>;
template class Basic_state<dvariable, dvv, dvm>;
template class Partition<dvariable, dvv, dvm>;
template class Base_parameter<dvariable, dvv, dvm>;
template class Derived_parameter<dvariable, dvv, dvm>;
