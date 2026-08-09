// const char* time_stamp = "$Date: 2008-02-29 10:56:34 +1300 (Fri, 29 Feb 2008) $\n";
// const char* penalties_cpp_id = "$Id: penalties.cpp 1869 2008-02-28 21:56:34Z fud $\n";

//############################## PENALTIES ##############################
#include "development.h"
#include "estimation_section.h"
#include "population_section.h"
#include "penalties.h"


/////////////////////////////////////////////////////////////////////////
template<CDVM>
void Penalties<DVM>::set_request_parameters(Parameter_set<DVM>& p){
  // Place requests for results from the population section. Pass these to the population
  // section using a set_requests call.
  DEBUG1("Penalties::set_request_parameters");
  for (unsigned int i=0; i<pen.size(); i++){
    pen[i]->set_request_parameters(p);}
}

template<CDVM>
void Penalties<DVM>::evaluate(Basic_population_section<DVM>& popn,
                              Parameter_set<DVM>& e,
                              Qs<DVM>& qs){
  // Evaluate each penalty, from popn.results, e or qs.q as necessary.
  // Leave the results in 'values'.
  DEBUG0("Penalties::evaluate");
  for (unsigned int i=0; i<pen.size(); i++){
    values[i] = pen[i]->evaluate(popn,e,qs);}
}

template<CDVM>
DOUBLE Penalties<DVM>::total(){
  // Used after a 'evaluate' call. Returns the total of all the penalties.
  DEBUG2("Penalties::total");
  DOUBLE result = 0;
  for (unsigned int i=0; i<pen.size(); i++){
    result += values[i];}
  return result;
}

template<CDVM>
void Penalties<DVM>::print(int print_values, ostream& out){
  // If values!=0, print the current values of the penalties as well as what they are.
  DEBUG2("Penalties::print");
  for (unsigned int i=0; i<pen.size(); i++){
    out << pen[i]->label << " :\n";
    pen[i]->print(out);
    if (print_values){
      out << "Current value: " << values[i] << '\n';}
  }
  out << '\n';
}

template<CDVM>
Penalties<DVM>::Penalties(Parameter_set<DVM>& e){
  // Construct the penalties object from the estimation dataset.
  DEBUG0("Penalties::Penalties");
  for (int i=1; i<=e.get_command_count("catch_limit_penalty"); i++){
    pen.push_back(new Catch_limit_penalty< DVM>(e,i));}
  for (int i=1; i<=e.get_command_count("similar_qs_penalty"); i++){
    pen.push_back(new Similar_qs_penalty< DVM>(e,i));}
  for (int i=1; i<=e.get_command_count("ratio_qs_penalty"); i++){
    pen.push_back(new Ratio_qs_penalty< DVM>(e,i));}
  for (int i=1; i<=e.get_command_count("derived_parameter_penalty"); i++){
    pen.push_back(new derived_parameter_penalty< DVM>(e,i));}
    
  values.resize(pen.size());
}

template<CDVM>
Penalties<DVM>::~Penalties(){
  DEBUG1("~Penalties");
  for (unsigned int i=0; i<pen.size(); i++){
    delete pen[i];}
}

template<CDVM>
Penalty<DVM>::Penalty(const std::string& _label){
  DEBUG2("Penalty::penalty");
  label = _label;
}


template<CDVM>
void Catch_limit_penalty<DVM>::set_request_parameters(Parameter_set<DVM>& p){
  p.put_int("requests.actual_catches",1);
}

template<CDVM>
DOUBLE Catch_limit_penalty<DVM>::evaluate(Basic_population_section<DVM>& popn,
                                          Parameter_set<DVM>& p,
                                          Qs<DVM>& qs){
  DEBUG1("Catch_limit_penalty::evaluate");
  if (!popn.annual_cycle->valid_fishery(fishery_name)){
        fatal("You have used an invalid fishery label " + fishery_name + " in the penalty labelled " + this->label);}
  if (!popn.results.fishing_pressure_limit_exceeded){ // no fishing pressure limit exceeded: no penalty
    return 0;
  } else {
    DOUBLE pen = 0;
    VECTOR actual(1,popn.results.actual_catches.size());
    VECTOR specified(1,popn.results.specified_catches.size());
    int count=1;
    typedef typename std::map<int,std::map<std::string,DOUBLE> >::iterator MAP_IT;
    for (MAP_IT i=popn.results.actual_catches.begin(); i!=popn.results.actual_catches.end(); ++i){
      actual[count++] = (i->second)[fishery_name];}
    count = 1;
    for (MAP_IT i=popn.results.specified_catches.begin(); i!=popn.results.specified_catches.end(); ++i){
      specified[count++] = (i->second)[fishery_name];}
    if (!log_scale){
      pen = sum(pow(actual-specified,2));
    } else {  // careful not to take log(0)
      for (int i=1; i<=actual.size(); i++){
        if (specified[i]>0){
          pen += pow(log(fmax(actual[i],specified[i]*0.1))-log(specified[i]),2);
        }
      }
    }
    return pen * multiplier;
  }
}

template<CDVM>
void Catch_limit_penalty<DVM>::print(ostream& out){
  out << "Catch limit penalty of " << multiplier << " x the sum of squares of ";
  if (!log_scale){
    out << "(actual catch - specified catch)";
  } else {
    out << "(log(actual catch) - log(specified catch))";
  }
  out << " for fishery " << fishery_name << " to disencourage breaking exploitation rate limits\n";
}

template<CDVM>
Catch_limit_penalty<DVM>::Catch_limit_penalty(Parameter_set<DVM>& e, int penalty_no)
  : Penalty<DVM>(e.get_string("catch_limit_penalty[" + itos(penalty_no) + "].label")){
  std::string command = "catch_limit_penalty[" + itos(penalty_no) + "].";
  log_scale = e.get_bool(command+"log_scale");
  fishery_name = e.get_string(command+"fishery");
  multiplier = e.get_constant(command+"multiplier");
}


template<CDVM>
DOUBLE Similar_qs_penalty<DVM>::evaluate(Basic_population_section<DVM>& popn,
                                         Parameter_set<DVM>& p,
                                         Qs<DVM>& qs){
  DEBUG1("Similar_qs_penalty::evaluate");
  DOUBLE q1, q2;
  if (q_method=="free"){
    q1 = p.get_estimable("q["+q1_name+"].q");
    q2 = p.get_estimable("q["+q2_name+"].q");
  } else {
    q1 = qs.q[q1_name];
    q2 = qs.q[q2_name];
  }
  if (fmin(q1,q2)<=0) fatal("Using similar_qs_penalty " + this->label + " has resulted in a log(0) error");
  DOUBLE pen = pow(log(q1)-log(q2),2);
  return pen * multiplier;
}

template<CDVM>
void Similar_qs_penalty<DVM>::print(ostream& out){
  out << "Similar q's penalty of " << multiplier << " x the square of (" << q1_name << " - " << q2_name << ") to induce the q's to be similar\n";
}

template<CDVM>
Similar_qs_penalty<DVM>::Similar_qs_penalty(Parameter_set<DVM>& e, int penalty_no)
  : Penalty<DVM>(e.get_string("similar_qs_penalty["+itos(penalty_no)+"].label")){
  std::string command = "similar_qs_penalty[" + itos(penalty_no) + "].";
  q1_name = e.get_string(command+"q1");
  q2_name = e.get_string(command+"q2");
  multiplier = e.get_constant(command+"multiplier");
  q_method = e.get_string("q_method","nuisance");
}

template<CDVM>
DOUBLE Ratio_qs_penalty<DVM>::evaluate(Basic_population_section<DVM>& popn,
                                         Parameter_set<DVM>& p,Qs<DVM>& qs){
  DEBUG1("Ratio_qs_penalty::evaluate");
  DOUBLE q1, q2;
  if (q_method=="free"){
    q1 = p.get_estimable("q["+q1_name+"].q");
    q2 = p.get_estimable("q["+q2_name+"].q");
  } else {
    q1 = qs.q[q1_name];
    q2 = qs.q[q2_name];
  }
  DOUBLE pen = log(q1) + 0.5 * pow(log((q1/q2)/mu)/sigma + sigma*0.5, 2);
  return pen;
}

template<CDVM>
void Ratio_qs_penalty<DVM>::print(ostream& out){
  out << "Ratio q's penalty (lognormal, with mu = " << mu << " and cv = " << cv << ", for " << q1_name << "/" << q2_name << ") to encouage the ratio of the q's to be near mu\n";
}

template<CDVM>
Ratio_qs_penalty<DVM>::Ratio_qs_penalty(Parameter_set<DVM>& e, int penalty_no)
  : Penalty<DVM>(e.get_string("ratio_qs_penalty["+itos(penalty_no)+"].label")){
  std::string command = "ratio_qs_penalty[" + itos(penalty_no) + "].";
  q1_name = e.get_string(command+"q1");
  q2_name = e.get_string(command+"q2");
  mu = e.get_constant(command+"mu");
  cv = e.get_constant(command+"cv");
  sigma = sqrt(log(1.0+cv*cv));
  q_method = e.get_string("q_method","nuisance");
}



template<CDVM>
DOUBLE derived_parameter_penalty<DVM>::evaluate(Basic_population_section<DVM>& popn,
                                          Parameter_set<DVM>& p,
                                          Qs<DVM>& qs){
  DEBUG1("Catch_limit_penalty::evaluate");
  
  Derived_parameter<DVM>* dp=0;
  dp=popn.state.derived_parameters[derived_parameter_name];
  if(dp==0){
    fatal("derived_parameter_penalty\n You ask for "+derived_parameter_name+",this is not a derived parameter");
  }
  if (dp->upper_bound==NA  || dp->lower_bound==NA){
     cerr << "Warning: derived_parameter_penalty\n You ask for "<<derived_parameter_name<<",it has got no bounds";
  } 
  return dp->pen * multiplier;

}

template<CDVM>
void derived_parameter_penalty<DVM>::print(ostream& out){
  out << "derived_parameter penalty of " << multiplier << " x the sum of squares of ";
  out << "0.1 x (calculated value - transformed value through posfun() ";
  out << " for derived parameter " << derived_parameter_name << " to discourage breaking boundary\n";
}

template<CDVM>
derived_parameter_penalty<DVM>::derived_parameter_penalty(Parameter_set<DVM>& e, int penalty_no)
  : Penalty<DVM>(e.get_string("derived_parameter_penalty[" + itos(penalty_no) + "].label")){
  std::string command = "derived_parameter_penalty[" + itos(penalty_no) + "].";
  derived_parameter_name = e.get_string(command+"derived_parameter");
  multiplier = e.get_constant(command+"multiplier");
}



//############################## END OF PENALTIES.cpp ##############################

// Create particular instantiations of the template
template class Penalties<double, dvector, dmatrix>;
template class Penalties<dvariable, dvv, dvm>;
