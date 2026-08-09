/*
template<CDVM>
double Parameter_set<DVM>::get_constant_user(std::string& command,std::string& subcommand1, std::string& subcommand2, const std::string& userparname,const double default_val){
    // get value for base parameter
    //subcoomand1 for parameter name ; subcommand2 for parameter value
    std::vector<std::string> labels;
    int count=get_command_count(command);
    if(count>0){
         labels=get_command_labels(command);             
         for (int i=0; i < count; i++){
                  if(present(command+"["+labels[i]+"]."+subcommand1)){       
                       if (get_string(command+"["+labels[i]+"]."+subcommand1)== userparname){
                               return(get_constant(command+"["+labels[i]+"]."+subcommand2,default_val));                                                  
                       }
                  }                    
         }
    }

    fatal("CASAL needs " + userparname + ", but does not find it in your parameter files");
}
*/

/*
template<CDVM>
DOUBLE Parameter_set<DVM>::get_estimable_user(std::string& command,std::string& subcommand1, std::string& subcommand2, const std::string& userparname,const DOUBLE default_val){
    // get value for base parameter
    //subcoomand1 for parameter name ; subcommand2 for parameter value
    std::vector<std::string> labels;
    int count=get_command_count(command);
    if(count>0){
         labels=get_command_labels(command);             
         for (int i=0; i < count; i++){
                  if(present(command+"["+labels[i]+"]."+subcommand1)){       
                       if (get_string(command+"["+labels[i]+"]."+subcommand1)== userparname){
                               return(get_estimable(command+"["+labels[i]+"]."+subcommand2,default_val));                                                  
                       }
                  }                    
         }
    }
    fatal("CASAL needs " + userparname + ", but does not find it in your parameter files");
}
*/

/*
std::string check_userparname(std::string& command,std::string& subcommand1, std::string& subcommand2, std::string& userparname, Parameter_set<DVM>& p, std::string source, std::vector<std::string>& permitted_types){
    // check user defined base or defined parameter
    //subcoomand1 for parameter name ; subcommand2 for parameter value
    string status,partype;
    std::vector<std::string> labels;
    int count=p.get_command_count(command);
    if(count>0){
         labels=p.get_command_labels(command);           
         for (int i=0; i < count; i++){
                  if(p.present(command+"["+labels[i]+"]."+subcommand1)){       
                       if (p.get_string(command+"["+labels[i]+"]."+subcommand1)== userparname){
                            status=p.dict.check(command,subcommand2,"P",0);
                            break;
                       }
                  }                    
         }
    }
    partype = status;
    if (!partype.empty() && !in(permitted_types,partype)){
         cerr << "You ask for parameter " + userparname + " in " + source + ". This parameter cannot be estimated because it is of type " + partype + ". Only parameters of types estimable, estimable_vector, can be estimated.";
         fatal("\n");
    }   
    return partype;
}

int Basic_fisheries<DVM>::apply(Basic_state<DVM>& s, int year,Parameter_set<DVM>& p,Basic_requests<DVM>* requests, Basic_results<DVM>* results){
{
    ......
     /* Something we might have to do if the fisheries are assumed to occur simutaneously     
     R.initialize();
     for (int f=0; f<n_fisheries_this_step; f++){
        R[1] += U[f] * selectivities[f];
     }
     limit_exceeded = 0;
     for (int f=0; f<n_fisheries_this_step; f++){
        Uobs_f = max(R[1]);
        if(Uobs_f > U_max[f]){
             limit_exceeded = 1;
             U[f] *= U_max[f]/Uobs_f;
        }
     }

     if (limit_exceeded){
          R.initialize();
          for (int f=0; f<n_fisheries_this_step; f++){
               R[1] += U[f] * selectivities[f];
         }
     }
     */
}  

/*
template<CDVM>
DOUBLE ParseEquation(const string& equation,const string command,int year,int step,Parameter_set<DVM>& p,Parameter_set<DVM>& e, Basic_state<DVM>& s){
       DEBUG1("ParseEquation");
       DOUBLE value; 
       vector<string> names;
       Parser<DOUBLE> parser(equation);                                
       try{
            names=parser.ExportNames();
       }
       catch (std::exception & e){
            cerr<<"Parser exception: " << e.what ();
            fatal("");
       }
       for(int j=0;j<names.size();j++){
            DOUBLE name_value=NA;
            string name_alias,name_offset,rest;
            decompose(names[j],name_alias,name_offset,rest);
            if(s.valid_partition(names[j])){
                 name_value=s.partition[s.col_names_indices[names[j]]];
            }
            if(name_value==NA){
                 if(name_offset=="" && rest==""){                                       
                      string partype,label;
                      partype=check_userparname(names[j],p,"",label);
                      if(partype=="estimable_vector"){
                           name_value=s.base_parameters[names[j]]->get(year); 
                      }
                 }//if(name_offset=="" && rest=="")
            }//if(name_value==NA)      
            if(name_value==NA){
                 if(rest==""){
                      Derived_parameter<DVM>* dependent_dp=0;
                      dependent_dp=s.derived_parameters[name_alias];
                      if(dependent_dp!=0){
                           int offset=0;
                           if(name_offset!=""){
                                offset=try_stoi(name_offset);
                                if(offset==NA|| offset>0){
                                     fatal(equation +"\n in " +command+" :offset "+name_offset+" of "+names[j]+" is not a leagal offset");
                                }
                           }
                           name_value=dependent_dp->get(year,step,offset);
                           if(name_value==NA){
                                fatal(command +"\n in " +equation+", depend on "+names[j]+ ", which has a NA value at step "+ dtos(step)+" in year "+dtos(year+offset));
                           }
                      }
                 }//if(rest="")
            }////if(name_value==NA)                
            if(name_value==NA){               
                 string partype = check_sysparname(names[j], p, e, ""); 
                 if(partype=="estimable"){
                      if (e.present(names[j])){ 
                           name_value = e.get_estimable(names[j]);
                      }else{                        
                           name_value = p.get_estimable(names[j]);
                      }    
                 }  
                 if(partype=="constant"){
                      if (e.present(names[j])){ 
                           name_value = e.get_constant(names[j]);
                      }else{                      
                           name_value = p.get_constant(names[j]);
                      }      
                 }
                 if(partype=="int"){
                      if (e.present(names[j])){ 
                           name_value = e.get_int(names[j]);
                      }else{                      
                           name_value = p.get_int(names[j]);
                      }      
                 }

            }//if(name_value==NA){
            if(name_value==NA){
                 fatal(command + "\n" +equation+", depend on " + names[j]+ ", which is not a constant,PARTITION,system paramter, or defined by @base_parameter or @derived_parameter!"); 
            }else{
                 parser[names[j]]=name_value;
                   }
            }//for
            try{
                 value = parser.Evaluate();
            }
            catch (std::exception & e){
                 cerr<<"Parser exception: " << e.what ();
                 fatal("");
            } 
       return value;
       
}


*/

