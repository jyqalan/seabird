// const char* time_stamp = "$Date: 2008-09-08 11:17:33 +1200 (Mon, 08 Sep 2008) $\n";
// const char* dictionary_cpp_id = "$Id: dictionary.cpp 2229 2008-09-07 23:17:33Z fud $\n";

//############################## DICTIONARY OF SeaBird COMMANDS #####################################
#include "development.h"
#include "dictionary.h"

//////////////////////////////////////////////////////////////////////////////////////////////////
bool Table_compare::operator()(const std::string& x, const std::string& y) const{
    int match=0;
    int xp=0, yp=0;

        if (in(x,"!") && !in(y,"!")){ // only x contains a !
          // check a regular-expression match, with ! a wildcard that can replace any number
          // if it matches then return 'not less than' (so not(x<y), not(y<x) -> x==y)
          while (xp != x.length()){
                if (x.substr(xp,1)=="!"){
          if (!in("0123456789",y.substr(yp,1))) break;
                  while (in("0123456789",y.substr(yp,1))){
                        yp++;
                    if (yp == y.length()) break;
          }
                } else if (x.substr(xp,1)==y.substr(yp,1)){
                  yp++;
                } else break;
                xp++;
                if (xp==x.length() && yp==y.length()){
                  match=1;
                  break;
                } else if (xp==x.length() || yp==y.length()) break;
          }
        } else if (in(y,"!") && !in(x,"!")){ // only y contains a !
      while (yp != y.length()){
                if (y.substr(yp,1)=="!"){
          if (!in("0123456789",x.substr(xp,1))) break;
                  while (in("0123456789",x.substr(xp,1))){
                        xp++;
                    if (xp == x.length()) break;
          }
                } else if (y.substr(yp,1)==x.substr(xp,1)){
                  xp++;
                } else break;
                yp++;
                if (yp==y.length() && xp==x.length()){
                  match=1;
                  break;
                } else if (yp==y.length() || xp==x.length()) break;
          }
        }
      if (match) return 0;
      
      //FD This allows for new subcommands to define base or derived parameters 
      if (in(x,"&") && in(y,"&")){
         if(x.substr(0,min(x.length(),y.length()))==y.substr(0,min(x.length(),y.length())))
              match=1;                                                                        
      }                                                         
      if (match) return 0;   
        return (x<y); // if we get this far there is no wildcard match - just use ordinary lexicographic comparison
}

// here type = switch/int/constant/estimable/constant_vector/estimable_vector/ogive/string/vector_of_strings
// file = P/E/O,
// use ! in the subcommand name to indicate 'any number'
#define set_command_with_argument(name,type,file) key=#file ":" #name; val=#type; table.insert(make_pair(key,val));
#define set_command_with_nolabel(name,file) key=#file ":" #name; val="nolabel"; table.insert(make_pair(key,val));
#define set_command_with_label(name,file) key=#file ":" #name; val="label"; table.insert(make_pair(key,val));
#define set_command_with_labelifrepeated(name,file) key=#file ":" #name; val="labelifrepeated"; table.insert(make_pair(key,val));
#define set_command_with_autonumber(name,file) key=#file ":" #name; val="autonumber"; table.insert(make_pair(key,val));
#define set_subcommand(command,subcommand,type,file) key=#file ":" #command "->" #subcommand; val=#type; table.insert(make_pair(key,val));
#define set_obsolete_command(name,file) key=#file ":" #name "@OBSOLETE"; val=""; table.insert(make_pair(key,val));
#define set_obsolete_subcommand(command,subcommand,file) key=#file ":" #command "->" #subcommand "@OBSOLETE"; val=""; table.insert(make_pair(key,val));

std::string Dictionary::check(std::string &command, std::string file, int nofatal){
    // checks whether the command is valid, issues an error message if not,
    // file should be "P"/"E"/"O",
    // returns one of the following: "error" "nolabel" "label" "autonumber" or a data type "switch", "int", "constant" etc
        DEBUG2("Dictionary::check(command)");
        if (file!="P" && file!="E" && file!="O"){
                fatal("In Dictionary::check, use file=""P"", ""E"", or ""O"".");}
        std::string key = file+":"+command;
        if (table.find(key) != table.end()){ // ie. key is in table
          return table[key];
        } else if (table.find(key+"@OBSOLETE") != table.end()){
          cerr << "Command " + command + " in " + (file=="P" ? "population" : (file=="E" ? "estimation" : "output")) + " parameter file is obsolete and not supported in the current version of SeaBird\n";
          bad_command = 1;
          return "error";
        } else {
                  if (!nofatal){
           cerr << "Command " + command + " in " + (file=="P" ? "population" : (file=="E" ? "estimation" : "output")) + " parameter file is not recognised by SeaBird. Is it misspelt, or in the wrong parameter file?\n";
           bad_command = 1;
              }
      return "error";
        }
}

std::string Dictionary::check(std::string &command, std::string &subcommand, std::string file, int nofatal){
    // checks whether the subcommand is valid, issues an error message if not,
    // file should be "P"/"E"/"O",
    // returns "error" or a data type "switch", "int", "constant" etc
        DEBUG2("Dictionary::check(subcommand)");
        if (file!="P" && file!="E" && file!="O"){
                fatal("In Dictionary::check, use file=""P"", ""E"", or ""O"".");}
        std::string key = file+":"+command+"->"+subcommand;
        if (table.find(key) != table.end()){ // ie. key is in table
                return table[key];
        } else if (table.find(key+"@OBSOLETE") != table.end()){
      cerr << "Subcommand " + subcommand + " of command " + command + " in " + (file=="P" ? "population" : (file=="E" ? "estimation" : "output")) + " parameter file is obsolete and not supported in the current version of SeaBird\n";
      bad_command = 1;
      return "error";
        } else {
                  if (!nofatal){
      cerr << "Subcommand " + subcommand + " of command " + command + " in " + (file=="P" ? "population" : (file=="E" ? "estimation" : "output")) + " parameter file is not recognised by SeaBird. Is it misspelt, or under the wrong command, or in the wrong parameter file?\n";
      bad_command = 1;
              }
      return "error";
        }
}

Dictionary::Dictionary(){
  DEBUG0("Dictionary::Dictionary");
  bad_command = 0;
  std::string key, val;
//Start extracting sbd.commands for S/R script from here
set_command_with_argument(comment,string,P)
set_command_with_argument(comment,string,E)
set_command_with_argument(comment,string,O)
     
set_command_with_argument(initial,int,P)
set_command_with_argument(current,int,P)
set_command_with_argument(final,int,P)
set_command_with_argument(n_classes,int,P)
set_command_with_argument(classes,vector_of_strings,P)
set_command_with_argument(fishery_initial_mortalities,contant_vector,P)
set_command_with_argument(selectivity_names,vector_of_strings,P)
set_command_with_argument(estimator,string,E)
set_command_with_argument(max_iters,int,E)
set_command_with_argument(max_evals,int,E)
set_command_with_argument(max_iters_intermediate,int,E)
set_command_with_argument(max_evals_intermediate,int,E)
set_command_with_argument(grad_tol,constant,E)
set_command_with_argument(n_projections,int,O)

set_command_with_argument(q_type,string,E)
set_command_with_label(q,E)

set_command_with_nolabel(annual_cycle,P)
set_command_with_nolabel(transition,P)
set_command_with_nolabel(survival,P)
set_command_with_nolabel(initialisation,P)
set_command_with_nolabel(recruitment,P)
set_command_with_nolabel(print,O)
set_command_with_nolabel(quantities,O)
set_command_with_label(fishery,P)
set_command_with_label(selectivity,P)
set_command_with_label(resight_p,P)
set_command_with_label(abundance,E)
set_command_with_label(relative_abundance,E)
set_command_with_label(proportions_at,E)
set_command_with_label(bycatches,E)
set_command_with_label(parameter,E)
set_command_with_label(mark_recapture,E)
set_command_with_label(mark_recapture_optimiser,E)

set_command_with_label(abundance,O) 
set_command_with_label(proportions_at,O)
set_command_with_label(bycatches,O)
set_command_with_label(parameter,O)

set_command_with_autonumber(base_parameter,P)
set_command_with_autonumber(derived_parameter,P)
set_command_with_autonumber(profile,E)
set_command_with_nolabel(MCMC,E)
set_command_with_autonumber(estimate,E)
set_command_with_autonumber(catch_limit_penalty,E)
set_command_with_autonumber(similar_qs_penalty,E)
set_command_with_autonumber(ratio_qs_penalty,E)
set_command_with_autonumber(derived_parameter_penalty,E)



set_subcommand(annual_cycle,time_steps,int,P)
set_subcommand(annual_cycle,recruitment_time,int,P)
set_subcommand(annual_cycle,transition_time,int,P)
set_subcommand(annual_cycle,fishery_times,constant_vector,P)
set_subcommand(annual_cycle,fishery_names,vector_of_strings,P)
set_subcommand(annual_cycle,surv_props,constant_vector,P)
set_subcommand(annual_cycle,midmortality_partition,string,P)

set_subcommand(transition,parameter_map,constant_vector,P)
set_subcommand(transition,parameters,estimable_vector,P)
set_subcommand(transition,parameter_names,vector_of_strings,P)

set_subcommand(recruitment,classes,vector_of_strings,P)
set_subcommand(recruitment,parameter_names,vector_of_strings,P)

set_subcommand(survival,parameter_map,constant_vector,P)
set_subcommand(survival,parameters,estimable_vector,P)
set_subcommand(survival,parameter_names,vector_of_strings,P)

set_subcommand(fishery,bycatches,estimable_vector,P)
set_subcommand(fishery,effort,constant_vector,P)
set_subcommand(fishery,q,estimable,P)
set_subcommand(fishery,years,constant_vector,P)
set_subcommand(fishery,U_max,constant,P)
set_subcommand(fishery,selectivity,string,P)
set_subcommand(fishery,randomisation_method,string,P)
set_subcommand(fishery,first_random_year,int,P)
set_subcommand(fishery,year_range,constant_vector,P)
set_subcommand(fishery,future_years,constant_vector,P)
set_subcommand(fishery,future_catches,constant_vector,P)
set_subcommand(fishery,future_effort,constant_vector,P)
set_subcommand(fishery,fixed_year,int,P)

   
set_subcommand(selectivity,parameter_map,constant_vector,P)
set_subcommand(selectivity,parameters,estimable_vector,P)
set_subcommand(selectivity,parameter_names,vector_of_strings,P)

set_subcommand(initialisation,parameter_map,constant_vector,P)
set_subcommand(initialisation,parameters,estimable_vector,P)
set_subcommand(initialisation,parameter_names,estimable_vector,P)
set_subcommand(initialisation,N0,estimable,P)
set_subcommand(initialisation,n_equilibrium,constant,P)
set_subcommand(initialisation,Ipartition,constant_vector,P)

set_subcommand(base_parameter,name,string,P)
set_subcommand(base_parameter,values,estimable_vector,P)
set_subcommand(base_parameter,year_blocks,constant_vector,P)
set_subcommand(base_parameter,randomisation_method,string,P)
set_subcommand(base_parameter,first_random_year_block,int,P)
set_subcommand(base_parameter,year_block_range,constant_vector,P)
set_subcommand(base_parameter,future_values,constant_vector,P)
set_subcommand(base_parameter,fixed_year_block,int,P)
set_subcommand(base_parameter,sigma_r,constant,P)
set_subcommand(base_parameter,rho,constant,P)
set_subcommand(base_parameter,mean,constant,P)



set_subcommand(derived_parameter,name,string,P)
set_subcommand(derived_parameter,step,int,P)
set_subcommand(derived_parameter,formula,string,P)
set_subcommand(derived_parameter,lower_bound,constant,P)
set_subcommand(derived_parameter,upper_bound,constant,P)
set_subcommand(derived_parameter,r,constant,P)

set_subcommand(q,q,estimable,E)
set_subcommand(q,b,estimable,E)
set_subcommand(q,q_method,string,E)

set_subcommand(resight_p,parameter_map,constant_vector,P)
set_subcommand(resight_p,parameters,estimable_vector,P)
set_subcommand(resight_p,parameter_names,vector_of_strings,P)

set_subcommand(profile,parameter,string,E)
set_subcommand(profile,element,int,E)
set_subcommand(profile,n,int,E)
set_subcommand(profile,l,constant,E)
set_subcommand(profile,u,constant,E)

set_subcommand(MCMC,start,constant,E)
set_subcommand(MCMC,length,int,E)
set_subcommand(MCMC,keep,int,E)
set_subcommand(MCMC,max_cor,constant,E)
set_subcommand(MCMC,covariance_adjustment,string,E)
set_subcommand(MCMC,min_diff,constant,E)
set_subcommand(MCMC,stepsize,constant,E)
set_subcommand(MCMC,adaptive_stepsize,switch,E)
set_subcommand(MCMC,adapt_at,constant_vector,E)
set_subcommand(MCMC,adaptive_covariance,switch,E)
set_subcommand(MCMC,adapt_covariance_at,constant_vector,E)
set_subcommand(MCMC,adaptive_covariance_discard,int,E)
set_subcommand(MCMC,adaptive_covariance_transitions,int,E)
set_subcommand(MCMC,adaptive_covariance_stepsize,constant,E)
set_subcommand(MCMC,proposal_t,switch,E)
set_subcommand(MCMC,df,int,E)
set_subcommand(MCMC,burn_in,int,E)
set_subcommand(MCMC,subsample_size,int,E)
set_subcommand(MCMC,systematic,switch,E)
set_subcommand(MCMC,prior_reweighting,switch,E)

set_subcommand(estimate,parameter,string,E) 
set_subcommand(estimate,same,string,E)
set_subcommand(estimate,phase,int,E)
set_subcommand(estimate,lower_bound,constant_vector,E)
set_subcommand(estimate,upper_bound,constant_vector,E)
set_subcommand(estimate,MCMC_fixed,switch,E)
set_subcommand(estimate,prior,string,E)
set_subcommand(estimate,mu,constant_vector,E)
set_subcommand(estimate,cv,constant_vector,E)
set_subcommand(estimate,stdev,constant_vector,E)
set_subcommand(estimate,A,constant_vector,E)
set_subcommand(estimate,B,constant_vector,E)
set_subcommand(estimate,rho,constant,E)
set_subcommand(estimate,m,constant_vector,E)
set_subcommand(estimate,s,constant_vector,E)
set_subcommand(estimate,r,constant,E)

set_subcommand(abundance,years,constant_vector,E)
set_subcommand(abundance,step,int,E)
set_subcommand(abundance,proportion_mortality,constant,E)
set_subcommand(abundance,selectivity,string,E)
set_subcommand(abundance,!,constant,E)

set_subcommand(relative_abundance,years,constant_vector,E)
set_subcommand(relative_abundance,step,int,E)
set_subcommand(relative_abundance,proportion_mortality,constant,E)
set_subcommand(relative_abundance,q,string,E)
set_subcommand(relative_abundance,curvature,switch,E)   
set_subcommand(relative_abundance,selectivity,string,E)
set_subcommand(relative_abundance,!,constant,E)

set_subcommand(proportions_at,years,constant_vector,E)
set_subcommand(proportions_at,step,int,E)
set_subcommand(proportions_at,proportion_mortality,constant,E)
set_subcommand(proportions_at,ogive,string,E)
set_subcommand(proportions_at,plus_group,switch,E)
set_subcommand(proportions_at,class_nums,constant_vector,E)
set_subcommand(proportions_at,!,constant_vector,E)
set_subcommand(proportions_at,sum_to_one,switch,E)

set_subcommand(bycatches,years,constant_vector,E)
set_subcommand(bycatches,fishery,string,E)
set_subcommand(bycatches,!,constant,E)

set_subcommand(parameter,parameter_name,constant_vector,E)
set_subcommand(parameter,years,constant_vector,E)
set_subcommand(parameter,!,constant,E)
 
set_subcommand(mark_recapture,step,int,E)
set_subcommand(mark_recapture,proportion_mortality,constant,E)
set_subcommand(mark_recapture,banded_no,constant_vector,E)
set_subcommand(mark_recapture,banded_!,constant_vector,E)
set_subcommand(mark_recapture,composite_class_indices,constant_vector,E)
set_subcommand(mark_recapture,composite_class_!,constant_vector,E)
set_subcommand(mark_recapture,resight_p,string,E)
set_subcommand(mark_recapture,optimiser,switch,E)

set_subcommand(mark_recapture_optimiser,banded_!,constant_vector,E)



set_subcommand(abundance,weight,constant,E)
set_subcommand(abundance,r,constant,E)
set_subcommand(abundance,dist,string,E)
set_subcommand(abundance,cv,constant,E)
set_subcommand(abundance,cv_!,constant,E)
set_subcommand(abundance,cvs_!,constant_vector,E)
set_subcommand(abundance,cv_process_error,estimable,E)
set_subcommand(abundance,stdev,constant,E)
set_subcommand(abundance,stdev_!,constant,E)
set_subcommand(abundance,stdevs_!,constant_vector,E)
set_subcommand(abundance,stdev_process_error,estimable,E)

set_subcommand(relative_abundance,weight,constant,E)
set_subcommand(relative_abundance,r,constant,E)
set_subcommand(relative_abundance,dist,string,E)
set_subcommand(relative_abundance,cv,constant,E)
set_subcommand(relative_abundance,cv_!,constant,E)
set_subcommand(relative_abundance,cvs_!,constant_vector,E)
set_subcommand(relative_abundance,cv_process_error,estimable,E)
set_subcommand(relative_abundance,stdev,constant,E)
set_subcommand(relative_abundance,stdev_!,constant,E)
set_subcommand(relative_abundance,stdevs_!,constant_vector,E)
set_subcommand(relative_abundance,stdev_process_error,estimable,E)

set_subcommand(proportions_at,weight,constant,E)
set_subcommand(proportions_at,r,constant,E)
set_subcommand(proportions_at,dist,string,E)
set_subcommand(proportions_at,cv,constant,E)
set_subcommand(proportions_at,cv_!,constant,E)
set_subcommand(proportions_at,cvs_!,constant_vector,E)
set_subcommand(proportions_at,cv_process_error,estimable,E)
set_subcommand(proportions_at,N,constant,E)
set_subcommand(proportions_at,N_!,constant,E)
set_subcommand(proportions_at,Ns_!,constant_vector,E)
set_subcommand(proportions_at,N_process_error,estimable,E)

set_subcommand(bycatches,weight,constant,E)
set_subcommand(bycatches,r,constant,E)
set_subcommand(bycatches,dist,string,E)
set_subcommand(bycatches,cv,constant,E)
set_subcommand(bycatches,cv_!,constant,E)
set_subcommand(bycatches,cvs_!,constant_vector,E)
set_subcommand(bycatches,cv_process_error,estimable,E)
set_subcommand(bycatches,stdev,constant,E)
set_subcommand(bycatches,stdev_!,constant,E)
set_subcommand(bycatches,stdevs_!,constant_vector,E)
set_subcommand(bycatches,stdev_process_error,estimable,E)

set_subcommand(parameter,weight,constant,E)
set_subcommand(parameter,r,constant,E)
set_subcommand(parameter,dist,string,E)
set_subcommand(parameter,cv,constant,E)
set_subcommand(parameter,cv_!,constant,E)
set_subcommand(parameter,cvs_!,constant_vector,E)
set_subcommand(parameter,cv_process_error,estimable,E)
set_subcommand(parameter,stdev,constant,E)
set_subcommand(parameter,stdev_!,constant,E)
set_subcommand(parameter,stdevs_!,constant_vector,E)
set_subcommand(parameter,stdev_process_error,estimable,E)

set_subcommand(catch_limit_penalty,label,string,E)
set_subcommand(catch_limit_penalty,fishery,string,E)
set_subcommand(catch_limit_penalty,log_scale,switch,E)
set_subcommand(catch_limit_penalty,multiplier,constant,E)

set_subcommand(derived_parameter_penalty,label,string,E)
set_subcommand(derived_parameter_penalty,derived_parameter,string,E)
set_subcommand(derived_parameter_penalty,multiplier,constant,E)

set_subcommand(similar_qs_penalty,label,string,E)
set_subcommand(similar_qs_penalty,q1,string,E)
set_subcommand(similar_qs_penalty,q2,string,E)
set_subcommand(similar_qs_penalty,multiplier,constant,E)

set_subcommand(ratio_qs_penalty,label,string,E)
set_subcommand(ratio_qs_penalty,q1,string,E)
set_subcommand(ratio_qs_penalty,q2,string,E)
set_subcommand(ratio_qs_penalty,mu,constant,E)
set_subcommand(ratio_qs_penalty,cv,constant,E)

set_subcommand(print,parameters,switch,O)
set_subcommand(print,unused_parameters,switch,O)
set_subcommand(print,population_section,switch,O)
set_subcommand(print,requests,switch,O)
set_subcommand(print,results,switch,O)
set_subcommand(print,initial_state,switch,O)
set_subcommand(print,state_annually,switch,O)
set_subcommand(print,state_every_step,switch,O)
set_subcommand(print,final_state,switch,O)
set_subcommand(print,estimation_section,switch,O)
set_subcommand(print,fits,switch,O)
set_subcommand(print,resids,switch,O)
set_subcommand(print,pearson_resids,switch,O)
set_subcommand(print,normalised_resids,switch,O)
set_subcommand(print,covariance,switch,O)
set_subcommand(print,eigenvalues,switch,O)
set_subcommand(print,fits_every_eval,switch,O)
set_subcommand(print,objective_every_eval,switch,O)
set_subcommand(print,parameters_every_eval,switch,O)
set_subcommand(print,parameter_vector_every_eval,switch,O)
	
set_subcommand(quantities,all_free_parameters,switch,O)	
set_subcommand(quantities,scalar_parameters,vector_of_strings,O)
set_subcommand(quantities,vector_parameters,vector_of_strings,O)
set_subcommand(quantities,base_parameters,vector_of_strings,O)
set_subcommand(quantities,derived_parameters,vector_of_strings,O)
set_subcommand(quantities,nuisance_qs,switch,O)
set_subcommand(quantities,lambda,switch,O)
set_subcommand(quantities,actual_catches,switch,O)
set_subcommand(quantities,fishing_pressures,switch,O)
set_subcommand(quantities,initialisation_parameters,switch,O)
set_subcommand(quantities,initialisation_at_class,switch,O)
set_subcommand(quantities,recruitment_at_class,switch,O)
set_subcommand(quantities,survival_at_class,switch,O)
set_subcommand(quantities,survival_parameters,switch,O)
set_subcommand(quantities,total_survival_at_class,switch,O)
set_subcommand(quantities,transition_at_class,switch,O)
set_subcommand(quantities,transition_parameters,switch,O)
set_subcommand(quantities,resight_p_at_class,switch,O)
set_subcommand(quantities,resight_p_parameters,switch,O)
set_subcommand(quantities,selectivity_at_class,switch,O)
set_subcommand(quantities,selectivity_parameters,switch,O)
set_subcommand(quantities,fits,switch,O)
set_subcommand(quantities,resids,switch,O)
set_subcommand(quantities,pearson_resids,switch,O)
set_subcommand(quantities,normalised_resids,switch,O)
set_subcommand(quantities,mark_recapture_X,switch,O)
set_subcommand(quantities,mark_recapture_P,switch,O)
set_subcommand(quantities,mark_recapture_neg_log_likelihoods,switch,O)

set_subcommand(abundance,years,constant_vector,O)
set_subcommand(abundance,step,int,O)
set_subcommand(abundance,proportion_mortality,constant,O)
set_subcommand(abundance,selectivity,string,O)	

set_subcommand(proportions_at,years,constant_vector,O)
set_subcommand(proportions_at,step,int,O)
set_subcommand(proportions_at,proportion_mortality,constant,O)
set_subcommand(proportions_at,ogive,string,O)
set_subcommand(proportions_at,plus_group,switch,O)
set_subcommand(proportions_at,class_nums,constant_vector,O)
set_subcommand(proportions_at,sum_to_one,switch,O)

set_subcommand(bycatches,years,constant_vector,O)
set_subcommand(bycatches,fishery,string,O)	

set_subcommand(parameter,parameter_name,constant_vector,O)
set_subcommand(parameter,years,constant_vector,O)
//End extracting sbd.commands for S/R script from here
}

#undef set_command_with_argument
#undef set_command_with_nolabel
#undef set_command_with_label
#undef set_command_with_autonumber
#undef set_subcommand
#undef set_obsolete_command
#undef set_obsolete_subcommand

//############################## END OF DICTIONARY.cpp #####################################
