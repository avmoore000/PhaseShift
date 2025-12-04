/*   
    Phase Shift
    By Andrew Moore and Kevin McCracken (University of Alaska Fairbanks)
    July 09, 2008
*/
#include <iostream>
#include <iomanip>
#include <fstream>
#include <vector>
#include <stdlib.h>

//#define UNIX //comment out for m$ windoze

using namespace std;

//int Instructions (int);
int PhaseIn();
int PhaseOut();

int main()
{
#ifdef UNIX
  system("clear");  //MAC Version
#else
  system ("CLS");    //Windows Version
#endif

  int choice = 0, selection = 0, file = 0;
 
 /* Choice variable holds the main menu choice, and the selection variable 
       holds the choices from the sub-menus. */
       
  while (choice != 3) //Stays in loop until user selects '4. Quit' in main menu.
  {
/**********************************Main Menu***********************************/
    selection = 0;
#ifndef UNIX
    system("CLS");
#endif
    cout << endl << endl;
    cout <<  setw(54) <<"Phase Shift Version 1.2" << endl;
    cout << "1.  PhaseIn "<<endl;
    cout << "2.  PhaseOut "<<endl;
    cout << "3.  Quit "<<endl;
    cout << "Please make a selection (1-3):  ";
    cin >> choice;
/******************************************************************************/ 
#ifdef UNIX
    system ("clear");  // MAC Version
#else
    system ("CLS"); //Windows Version
#endif
    switch (choice)  //Controls program based on choices in main menu.
    { // Begin switch (choice)
      case 1:
      {
        while (selection != 2)
        {
/***************************************PhaseIn Submenu************************/
          cout << endl << endl;
          cout << setw(46) << "PhaseIn" << endl;
          cout << "1. Convert a file" << endl;
          cout << "2. Quit" << endl;
          cout << "Please make a selection (1-2):  ";
          cin >> selection;
/******************************************************************************/
#ifdef UNIX
          system("clear"); //Mac Version
#else
          system ("CLS"); //Windows Version
#endif
          switch (selection)
          {
            case 1:
            {
              PhaseIn(); //Calls the PhaseIn routine.
              break;
            }
            case 2:
            {
              cout << "Thank you for using PhaseIn.  Have a nice day" <<endl<<endl<<endl;
#ifndef UNIX
              system ("PAUSE");
#endif
              break;
            }
          }
        }
        break;
      }
      case 2:
      {
        while (selection != 2)
        {
/*********************************PhaseOut Sub-menu****************************/
          cout << endl << endl;
          cout << setw(43) << "PhaseOut" << endl;
          cout << "1. Covert a file" << endl;
          cout << "2. Quit" << endl;
          cout << "Please make a selection  (1-2): ";
          cin >> selection;
/******************************************************************************/
#ifdef UNIX
          system("clear"); //Mac Version
#else
          system ("CLS"); //Windows Version
#endif
          switch (selection)
          {
            case 1:
            {
              PhaseOut(); //Calls the PhaseOut routine
              break;
            }
            case 2:
            {
              cout << "Thank you for using PhaseOut.  Have a nice day."<<endl<<endl<<endl;
#ifndef UNIX
              system("PAUSE");
#endif
              break;
            }
          }
        }
        break;
      }
      case 3: //Exits the program nicely.
      {
        cout << "Thank you for using our program.  Have a nice day."<<endl<<endl<<endl;
        break;
      }
      default: //Error in user input
      {
        cout << "That is not a valid selection, please enter a selection 1-3.";
      }
    }
  }
#ifndef UNIX
 system("PAUSE"); //Windows Version
#endif
    return 0;
}

int PhaseOut() //Takes output Se-Al formatted file and converts it to a nexus file.
{
  ifstream input;
  ofstream output;
  int fileType = 0, fileLine = 0, counter = 0, taxa = 0, characters = 0, multi = -1, length = 0;
  string temp = "", temp2 = "", tempmulti = "", templine1 = "", templine2 = "", ntax = "", nchar = "", MultiAllelicStates = "", SampleName = "", line1 = "", line2 = "";
  char inname[72], outname[72], temp3[10], temp4[10];
  
  cout << "Is the input file (1) a Se-Al formatted file, or (2) a Phylip file?  "; //Choice 1 is Se-Al, 2 is Phylip.
  cin >> fileType;
  cout << "Please enter the name and path of the input file:  ";
  cin >> temp;
  
  for (int i = 0; i < 72; i++)
  {
    inname[i] = outname[i] = 0;
  }
  
  for (int i = 0; i < temp.length(); i++)
  {
    inname[i] = temp[i]; //Sets element i of the inname array equal to element i of the temp string.
  }
  temp = "";
  
  
  cout << "Please enter the prefix for the output file:  ";
  cin >> temp;
  
  for (int i = 0; i < temp.length(); i++)
  {
    outname[i] = temp[i];
  }
  temp = "";
  output.open(outname,ios::out);
  //input.open(inname,ios::in); //Causes the input file pointer to be directed to the inname file, and opens it as an input stream.
#ifdef UNIX
  /* Mac Only */////////////////////////
 rename(inname,"Nexus.txt"); //Renames input file to Nexus.txt
 input.close();
 system("cat Nexus.txt | tr '\r' '\n' | tr -s '\n' > unixInputFile.txt"); //Converts input file to unix format
 rename("unixInputFile.txt",inname); //Renames the file back to innname
 input.open(inname,ios::in); //Reopens file
#endif
 /**********************************///
 
  while (!input.eof())
  {
    getline(input,temp);
    /*if (fileLine < 3)
    {
       fileLine++;
    }*/
    /*else
    {*/ // Outer Else
    if (fileLine == 3)
    {
      for (int i = 0; i < temp.length(); i++)
      {
        if (counter == 0)
        {
          if (temp[i] == '=')
          {
            counter++;
          }
        }
        else
        {
          if (counter == 1)
          {
            if (temp[i] != ' ')
            {
              ntax += temp[i];
            }
            else
            {
              counter++;
            }
          }
          else
          {
            if (counter == 2)
            {
              if (temp[i] == '=')
              {
                counter++;
              }
            }
            else
            {
              if (counter == 3)
              {
                if (temp[i] != ';')
                {
                  nchar += temp[i];
                }
              }
            }
          }
        }
      }
      for (int i = 0; i < ntax.length(); i++)
      {
        temp3[i] = ntax[i];
      }
      for (int i = 0; i < nchar.length(); i++)
      {
        temp4[i] = nchar[i];
      }
      taxa = atoi(temp3);
      characters = atoi(temp4);
      
      output << ntax << endl << nchar << endl << "P ";
      
      for (int i = 1; i <= characters; i++)
      {
        output << i << " ";
        tempmulti += "S";   
      }
      
      cout << "Please enter the sites with multiple alleles (>2), enter a zero when finished: ";
      
      while (multi != 0)
      {
        cin >> multi;
        if (multi > 0)
        {
          tempmulti[multi-1] = 'M';
        }
      }
      
      for (int i = 0; i < tempmulti.length(); i++)
      {
        MultiAllelicStates += tempmulti[i];
        MultiAllelicStates += ' ';
      }
      output << endl << MultiAllelicStates << endl;
      counter = 0;
      multi = 0;
cout << "howdy" << endl;
    }//End of if (fileLine == 3)
    else
    {
      if (fileLine > 5)
      {
        if ((temp[1] != '[') && (temp[1] != ';') && (temp.compare("End;") != 0) && (temp[0] != ';'))
        {
          for (int i = 1; i < temp.length(); i++)
          {
            if (counter == 0)
            {
              if (temp[i] != ' ')
              {
                 SampleName += temp[i];
              }
              else
              {
                counter++;
              }
            }
            else
            {
              if (temp[i] != ' ')
              {
                templine1 += temp[i];
                templine2 += temp[i];
              }
            }
          }
          length = templine1.length();
          for (int i = 0; i < length; i++)
          {
            if (tempmulti[i] == 'S')
            {//Begin MultiAllelicStates = S
              if ((templine1[i] == 'A') || (templine1[i] == 'C') || (templine1[i] == 'G') || (templine2[i] == 'T'))
              {
                line1 += templine1[i];
                line2 += templine1[i];
              }
              else
              {
                if (templine1[i] == 'R')
                {
                   line1 += 'A';
                   line2 += 'G';
                }
                else
                {
                  if (templine1[i] == 'Y')
                  {
                    line1 += 'C';
                    line2 += 'T';
                  }
                  else
                  {
                    if (templine1[i] == 'M')
                    {
                      line1 += 'A';
                      line2 += 'C';
                    }
                    else
                    {
                      if (templine1[i] == 'K')
                      {
                        line1 += 'G';
                        line2 += 'T';
                      }
                      else
                      {
                        if (templine1[i] == 'S')
                        {
                          line1 += 'C';
                          line2 += 'G';
                        }
                        else
                        {
                          if (templine1[i] == 'W')
                          {
                            line1 += 'A';
                            line2 += 'T';
                          }
                          else
                          {
                            if (templine1[i] == '-')
                            {
                              line1 += 'Z';
                              line2 += 'Z';
                            }
                            else
                            {
                              if (templine1[i] == 'a')
                              {
                               line1 += 'A';
                               line2 += 'Z';
                              }
                              else
                              {
                                if (templine1[i] == 'c')
                                {
                                  line1 += 'C';
                                  line2 += 'Z';
                                }
                                else
                                {
                                  if (templine1[i] == 'g')
                                  {
                                    line1 += 'G';
                                    line2 += 'Z';
                                  }
                                  else
                                  {
                                    if (templine1[i] == 't')
                                    {
                                      line1 += 'T';
                                      line2 += 'Z';
                                    }
                                    else
                                    {
                                      if ((templine1[i] == '?') || (templine1[i] == 'N') || (templine1[i] == '.'))
                                      {
                                        line1 += '?';
                                        line2 += '?';
                                      }
                                    }
                                  }
                                }
                              }
                            }
                          }
                        }
                      }
                    }
                  }
                }
              }
              line1 += ' ';
              line2 += ' ';
            }//End MultiAllelicStates = S 
            else
            {
              if (tempmulti[i] == 'M')
              {//Begin MultiAllelicStates = M
                if (templine1[i] == 'A')
                {
                  line1 += '1';
                  line2 += '1';
                }
                else
                {
                  if (templine1[i] == 'C')
                  {
                    line1 += '2';
                    line2 += '2';
                  }
                  else
                  {
                    if (templine1[i] == 'G')
                    {
                      line1 += '3';
                      line2 += '3';
                    }
                    else
                    {
                      if (templine1[i]== 'T')
                      {
                        line1 += '4';
                        line2 += '4';
                      }
                      else
                      {
                        if (templine1[i] == 'R')
                        {
                          line1 += '1';
                          line2 += '3';
                        }
                        else
                        {
                          if (templine1[i] == 'Y')
                          {
                            line1 += '2';
                            line2 += '4';
                          }
                          else
                          {
                            if (templine1[i] == 'M')
                            {
                              line1 += 'A';
                              line2 += 'C';
                            }
                            else
                            {
                              if (templine1[i] == 'K')
                              {
                                line1 += '3';
                                line2 += '4';
                              }  
                              else
                              {
                                if (templine1[i] == 'S')
                                {
                                  line1 += '2';
                                  line2 += '3';
                                }
                                else
                                {
                                  if (templine1[i] == 'W')
                                  {
                                    line1 += '1';
                                    line2 += '4';
                                  }
                                  else
                                  {
                                    if (templine1[i] == '-')
                                    {
                                      line1 += '5';
                                      line2 += '5';
                                    }
                                    else
                                    {
                                      if (templine1[i] == 'a')
                                      {
                                        line1 += '1';
                                        line2 += '5';
                                      }
                                      else
                                      {
                                        if (templine1[i] == 'c')
                                        {
                                          line1 += '2';
                                          line2 += '5';
                                        }
                                        else
                                        {
                                          if (templine1[i] == 'g')
                                          {
                                            line1 += '3';
                                            line2 += '5';
                                          }
                                          else
                                          {
                                            if (templine1[i] == 't')
                                            {
                                              line1 += '4';
                                              line2 += '5';
                                            } 
                                            else
                                            {
                                              if ((templine1[i] == '?') || (templine1[i] == 'N') || (templine1[i] == '.'))
                                              {
                                                line1 += '?';
                                                line2 += '?';
                                              }
                                            }                                                                                         
                                          }
                                        }
                                      }
                                    }
                                  }
                                }
                              }
                            }
                          }
                        }
                      }
                    }
                  }
                }
                
                line1 += ' ';
                line2 += ' ';
              }//End MultiAllelicStates = S 
            }
          }
          output << SampleName << endl << line1 << endl << line2 << endl;
          counter = 0;
        }
      }
    }//End of Inner Else
    //}//Outer Else
    SampleName = "";
    line1 = "";
    line2 = "";
    templine1 = "";
    templine2 = "";
    fileLine++;
cout << "howdy2" << endl;
  }
    
  input.close();
  output.close();
    
  return 0;
}

int PhaseIn() // Converts file to a PHASE format file.
{
  ifstream input;  //Accepts Phase file as input
    ofstream a; // Points to the Alleles output file
    ofstream g; // Points to the Genotypes Output file
    string line = "", line2 = "", temp = "", prefix = "", NumberOfIndividuals = "", NumberOfCharacters = "", Haplotype = "", Genotype = "", SampleName = "", p1temp = "", p2temp = "", tempLine1 = "", tempLine2 = "";    char inname[72], aname[72], gname[72], temp1[10], temp2[10]; // Converts the file names to character sequences.
    int multi = 0, multiCounter = 0, counter = 0, counter2 = 0, section = 0, vector_size = 1, individuals = 0, characters = 0, space = 0, place = 0, p1 = 0, p2 = 0, changer = 0, output_type = 0, outcounter = 0; 
    vector <string> Geno(1); //Table containing the genotype output format
    vector <string> Allele(1); //Table containing the allele output format.
    vector <string> FileNames(3); //Table containing the user specified file names.
  
  cout << "Please enter the input file name:  ";
    cin >> line;
    FileNames.at(0) = line;
    line = "";
    cout<< "Please enter the prefix for the output files:  ";
    cin >> prefix;
	line += prefix;
	line += "-alleles.txt";
    FileNames.at(1) = line;
    line = "";
    line += prefix;
    line += "-genotypes.txt";
    FileNames.at(2) = line;
	cout << "Format output file as (1) Nexus or (2) Phylip?  ";
	cin >> output_type;
    cout << "How many multi allelic (>2) sites are present in the file?  ";
    cin >> multi;
  
  if (multi == 0)
    {
       multi = 1;
    }
    multi *= 2;
  //cout << "Multi = " << multi << endl;
  line = "";
    
    for (int i = 0; i < 10; i++)
    {
        temp1[i] = temp2[i] = 0;
    }
    
    for (int i = 0; i < 72; i++)
    {
        inname[i] = aname[i] = gname[i] = 0;
    }
  
  for (int i = 0; i < 3; i++)
    { //Begin Outer for
    
        line = FileNames.at(i); //Sets the line variable equal to string i in the table.
        
        for (int j = 0; j < line.length(); j++)
        {//Begin inner for
            if (i == 0)
            {
                  inname[j] = line[j];  //Converts the input file name into a character sequence.
            }
            else
            {
                if (i == 1)
                {
                      aname[j] = line[j]; //Converts the allele file name into a character sequence
                }
                else
                {
                    if (i == 2)
                    {
                          gname[j] = line[j]; //Converts the genotypes file name into a character sequence.
                    }
                }
            }
        }//End inner for
        line = "";
    }//End Outer for
  
  input.open(inname,ios::in);
#ifdef UNIX
  /* Mac Only */////////////////////////
  rename(inname,"Nexus.txt"); //Renames input file to Nexus.txt
  input.close();
  system("cat Nexus.txt | tr '\r' '\n' | tr -s '\n' > unixInputFile.txt"); //Converts input file to unix format
  rename("unixInputFile.txt",inname); //Renames the file back to innname
  input.open(inname,ios::in); //Reopens file
  /**********************************///
#endif
  a.open(aname,ios::out);
  g.open(gname,ios::out);
  
  while (!input.eof())
    {
          getline(input,line);
          
          if (section == 0)
          {//Begin section 0
               if (line.compare("BEGIN INPUT_SUMMARY") == 0)
               {
                  section++;
               }    
          }//End section 0
          else
          {
              if (section == 1)
              {//Begin section 1
                       if (counter == 0) //At the number of individuals line
                       {
                          for (int i = 0; i < line.length(); i++)
                          {//Begin for
                                   if (line[i] == ':')
                                   {
                                      counter++;
                                   }
                                   else
                                   {
                                       if (counter == 1)
                                       {
                                          if (line[i] != ' ')
                                          {
                                             NumberOfIndividuals += line[i];
                                          }
                                       }
                                   }
                          }//end for
                       }//At the end of number of individuals line
                       else
                       {
                           if (counter == 1) //At the number of characters line
                           {
                              for (int i = 0; i < line.length(); i++)
                              {//Begin for
                                       if (line[i] == ':')
                                       {
                                          counter++;
                                       }
                                       else
                                       {
                                           if (counter == 2)
                                           {
                                              if (line[i] != ' ')
                                              {
                                                 NumberOfCharacters += line[i];
                                              }
                                           }
                                       }
                              }//End for
                              //cout << "Number of Individuals = " << NumberOfIndividuals << endl << "Number of Characters = " << NumberOfCharacters << endl;
                           } //At the end of the number of characters line
                       }
                       
                       for (int i = 0; i < NumberOfIndividuals.length(); i++) //Loop to convert the NumberOfIndividuals string into a character array.
                       {
                           temp1[i] = NumberOfIndividuals[i];
                       }
                       for (int i = 0; i < NumberOfCharacters.length(); i++) //Loop to convert the NumberOfCharacters string into a character array.
                       {
                           temp2[i] = NumberOfCharacters[i];
                       }
                       
                       individuals = atoi(temp1); //Converts the temp1 character array into an integer.
                       characters = atoi(temp2); //Converts the temp2 character array into an integer.
                       
                       if (counter == 2)
                       {
                                   //cout << "Individuals = " << individuals << " Characters = " << characters << endl;
                                   if (output_type == 1)
                                   {
                                      a << "#NEXUS\n\nBegin DATA;\n\tDimensions ntax=" << individuals << " nchar=" << characters <<";\n";
                                      a << "\tFormat datatype=dna gap=-;\n\toptions gapmode=newstate;\n\tMatrix\n\n";
                                      g << "#NEXUS\n\nBegin DATA;\n\tDimensions ntax=" << individuals << " nchar=" << characters <<";\n";
                                      g << "\tFormat datatype=dna gap=-;\n\toptions gapmode=newstate;\n\tMatrix\n\n";
                                   }
                                   else
                                   {
                                       if (output_type == 2)
                                       {
                                          a << individuals << " " << characters << endl;
                                          g << individuals << " " << characters << endl;
                                       }
                                   }
                                   
                                   //cout << "Geno size = " << Geno.size() << endl << "Allele size = " << Allele.size() << endl;
                                   counter++;
                       }
                       if (counter == 3)
                       {
                          if (line.compare("BEGIN LIST_SUMMARY") == 0)
                          {
                             counter = 0;
                             section++;
                          }
                       }
              }//End section 1
              else
              {
                  if (section == 2)
                  {//Begin Section 2
                           changer = 0;
                          
                           if (line.compare("END LIST_SUMMARY") != 0)
                           {//Begin if not END LIST_SUMMARY
                              counter++; //Keeps track of the number of haplotypes in the file.
                              Haplotype = "["; //Puts opening comment bracket in front of haplotype number
                              Genotype = "["; //Puts opening comment bracket in front of genotype number
                              space = 0; //Used to keep track of which space the program is on.
                              place = 0; //Used to determine which bracket should be added to the haplotype.
                              multiCounter = -1; //Used to track multi allelic sites
                              for (int i = 0; i < line.length(); i++)
                              {//Begin for
                                  if (space == 0)
                                  {
                                     if (line[i] != ' ')
                                     {
                                        space++;
                                     }
                                  }
                                  if (space == 1)
                                  {
                                     if ((line[i] == ' ') && (multiCounter == -1))
                                     {
                                        if (place == 0)
                                        {
                                           Haplotype += "]"; //Encloses haplotype number
                                           Genotype += "]";
                                           Haplotype += "\t" ;
                                           Genotype += "\t"; //Encloses genotype number
                                           place++;
                                           multiCounter++;
                                           changer = 1;
                                           Haplotype += line[i];
                                           Genotype += line[i];
                                        }                       
                                     }
                                     else
                                     {
                                         if (line[i] == ' ')
                                         {
                                            if (multiCounter < multi)
                                            {
                                              // cout << multiCounter << endl;
                                               multiCounter++;
                                            }
                                         }
                                         if (multiCounter == multi)
                                         {
                                            //Haplotype += line[i];
                                            multiCounter++;
                                         }
                                         else
                                         {
                                                if (multiCounter < multi)
                                                {
                                                   if (line[i] != ' ')
                                                   {              
                                                                  Haplotype += line[i];
                                                                  Genotype += line[i];
                                                   }
                                                }
                                                else
                                                {
                                                    if (multiCounter > multi)
                                                    {
                                                       if (multiCounter == (multi+1))
                                                       {
                                                          Haplotype += line[i];
                                                       }
                                                       if ((line[i] == ' ') && (multiCounter < (multi+2)))
                                                       {
                                                          multiCounter++;
                                                       }
                                                       if ((multiCounter == (multi+2)) || (multiCounter == (multi+3)))
                                                       {
                                                          if ((line[i] != ' ') && (multiCounter < (multi+3)))
                                                          {
                                                             Haplotype += '[';
                                                             Haplotype += line[i];
                                                             multiCounter++;
                                                          }
                                                          //Haplotype += line[i];
                                                          
                                                       }
                                                    }
                                                }
                                         }
                                     }
                                  }
                              }//End for
                              
                              Haplotype += ']'; //Closing bracket for frequency

                              Allele.resize(counter); //Resizes the Allele table to fit the number of haplotypes.
                             
                                 Allele.at(counter-1) = Haplotype; //Places Haplotype in the Allele table.
                              
                              Geno.resize(counter); //Resizes the Genotypes table to fit the number of haplotypes.
                              
                           }//End if not END LIST_SUMMARY
                           else
                           {
                                  for (int i = 0; i < Allele.size(); i++)
                                  {//Begin Allele for
                                      changer = 0;
                                      line = Allele.at(i);
                                      for (int z = 0; z < line.length(); z++)
                                      {//Begin inner for
                                          if (changer == 0)
                                          {
                                             if (line[z] == ']')
                                             {
                                                changer++;
                                             }
                                          }
                                          else
                                          {
                                              if (changer == 1)
                                              {
                                                 if ((line[z] == '1') || (line[z] == 'A'))
                                                 {
                                                    line[z] = 'A';
                                                 }
                                                 else
                                                 {
                                                     if ((line[z] == '2') || (line[z] == 'C'))
                                                     {
                                                        line[z] = 'C';
                                                     }
                                                     else
                                                     {
                                                         if ((line[z] == '3') || (line[z] == 'G'))
                                                         {
                                                             line[z] = 'G';
                                                         }
                                                         else
                                                         {
                                                             if ((line[z] == '4') || (line[z] == 'T'))
                                                             {
                                                                line[z] = 'T';
                                                             }
                                                             else
                                                             {
                                                                 if ((line[z] == '5') || (line[z] == 'Z'))
                                                                 {
                                                                    line[z] = '-';
                                                                 }
                                                                 else
                                                                 {
                                                                     if (line[z] == '[')
                                                                     {
                                                                        changer++;
                                                                     }
                                                                 }
                                                             }
                                                         }        
                                                     }
                                                 }
                                              }
                                          }
                                      }//End inner for
                                      space = 0;
                                      tempLine1 = "";
                                      line2 = line;
                                      for (int i = 0; i < line2.length(); i++)
                                      {
                                          if (space == 0)
                                          {
                                             if (line2[i] != '[')
                                             {
                                                tempLine1 += line2[i];
                                             }
                                             else
                                             {
                                                 space++;
                                             }
                                          }
                                          if (space == 1)
                                          {
                                             if (line2[i] != ']')
                                             {
                                                tempLine1 += line2[i];
                                             }
                                             else
                                             {
                                                 space++;
                                             }
                                          }
                                          else
                                          {
                                              if (space == 2)
                                              {
                                                 tempLine1 += line2[i];
                                              }
                                          }
                                      }
                                      line2 = tempLine1;
                                      tempLine1 = "";
                                      
                                      for (int i = 0; i < line2.length(); i++)
                                      {
                                          if (line[i] != '[')
                                          {
                                             tempLine1 += line2[i];
                                          }
                                      }
                                      a << tempLine1 << endl;

                                      changer = 0;
                                      temp = "";
                                      line2 = "";
                                      
                                      for (int i = 0; i < tempLine1.length(); i++)
                                      {
                                          if (changer == 0)
                                          {
                                             if (tempLine1[i] == ' ')
                                             {
                                                changer++;
                                             }
                                          }
                                          else
                                          {
                                              if (changer == 1)
                                              {
                                                 if (tempLine1[i] != '[')
                                                 {
                                                    line2 += tempLine1[i];
                                                 }
                                                 else
                                                 {
                                                     changer++;
                                                 }
                                              }
                                          }
                                      }
                                      
                                      Geno.at(counter2) = line2;
                                      
                                      counter2++;
                                      tempLine1 = "";
                                      line2 = "";
                                      outcounter = 0;
                                  }//End Allele for
                                  space = 0;
                                  place = 0;
                                  changer = 0;
                                  section++;
                           }
                  }//End Section 2
                  else
                  {
                      if (section == 3)
                      {//Begin Section 3
                               if (place == 0)
                               {
                                         if (line.compare("BEGIN BESTPAIRS_SUMMARY") == 0)
                                         {
                                            place++;
                                         }
                               }   
                               else
                               {
                                   if (place == 1)
                                   {
                                      if (line.compare("END BESTPAIRS_SUMMARY") != 0)
                                      {
                                         space = 0;
                                         SampleName = "";
                                         p1temp = "";
                                         p2temp = "";
                                         for (int i = 0; i < 10; i++)
                                         {
                                             temp1[i] = temp2[i] = 0;
                                         }
                                         
                                         for (int i = 0; i < line.length(); i++)
                                         {//Begin for
                                             if (space == 0)
                                             {//Begin space = 0
                                                if (line[i] != ':')
                                                {
                                                   SampleName += line[i]; //Sets sample name equal to the name of the sample.
                                                }
                                                else
                                                {
                                                    space++;
                                                }
                                             }//End space = 0
                                             else
                                             {
                                                 if (space == 1)
                                                 {//Begin space = 1
                                                    if (line[i] == '(')
                                                    {
                                                                space++;
                                                    }
                                                 }//End space = 1
                                                 else
                                                 {
                                                     if (space == 2)
                                                     {//Begin space = 2
                                                              if (line[i] != ',')
                                                              {
                                                                 p1temp += line[i];
                                                              }
                                                              else
                                                              {
                                                                  space++;
                                                              }
                                                     }//End space = 2
                                                     else
                                                     {
                                                         if (space == 3)
                                                         {//Begin space = 3
                                                                  if (line[i] != ')')
                                                                  {
                                                                     p2temp += line[i];
                                                                  }
                                                                  else
                                                                  {
                                                                      space++;
                                                                  }
                                                         }//End space = 3
                                                     }
                                                 }
                                             }
                                         }//End for
                                         
                                         for (int i = 0; i < p1temp.length(); i++)
                                         {
                                             temp1[i] = p1temp[i];
                                         }
                                         for (int i = 0; i < p2temp.length(); i++)
                                         {
                                             temp2[i] = p2temp[i];
                                         }
                                        
                                         p1 = atoi(temp1);
                                         p2 = atoi(temp2);
                                         tempLine1 = "";
                                         tempLine2 = "";
                                         p1temp = "";
                                         p2temp = "";
                                         outcounter = 0;
                                         if (output_type == 1)
                                         {
                                            g << SampleName << "a ";
                                            g << "\t" << Geno.at(p1-1) << "\n" << SampleName << "b ";
                                            g << "\t" << Geno.at(p2-1) << "\n";
                                         }
                                         else
                                         {
                                             if (output_type == 2)
                                             {
                                                g << SampleName << "a ";
                                                g << right << Geno.at(p1-1) << "\n" << SampleName << "b ";
                                                g << right << Geno.at(p2-1) << "\n";
                                                
                                             }
                                         }
                                         
                                         
                                      }
                                      else
                                      {
                                          place++;
                                      }
                                   }
                               }
                      }//End Section 3
                  }
              }
          }
      
    }
    if (output_type == 1)
    {
       a << endl << ";\n\nend;\n";
       g << endl << ";\n\nend;\n";
    }
    input.close();
    a.close();
    g.close();
#ifndef UNIX
    system ("PAUSE");
#endif
    return 0;
}
