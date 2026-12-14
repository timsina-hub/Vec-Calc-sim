/*
	Author: Kalo damai(Prasanna Timsina)
	I am on tinder, find me and feel free to criticize whatever this is;) 
*/



#include <iostream>
#include <fstream>
#include <iomanip>
class Vector_fields{
	public:
		float position_vector[3] = {0.0,0.0,0.0};
		float vector_field_function[3][3] = {
			{0.0,0.0,0.0},
			{0.0,0.0,0.0},
			{0.0,0.0,0.0}
		};

		void take_positon(){
			int i=0;
			for(i=0;i<3;i++)
			{
				std::cout<<"Initial_position(x,y,z): ";
				std::cin>>position_vector[i];
			}
			
		}
		void take_vector_field()
		{
			int i=0;
			int j=0;

			for(i=0;i<3;i++)
			{
				for(j=0;j<3;j++)
				{
					std::cout<<"Vector Field function["<<i<<"]"<<",["<<j<<"]: ";
					std::cin>>vector_field_function[i][j];
				}
			}
		}
		void approximate_path()
                {
                    double time_window;
                    double current_time = 0.0;
                    double step;

                    std::cout << "Time window: ";
                    std::cin >> time_window;

                    std::cout << "Time step: ";
                    std::cin >> step;

                    if (!std::cin || step <= 0 || time_window <= 0)
                    {
                        std::cerr << "Invalid simulation parameters\n";
                        return;
                    }

    
                    std::ofstream file("trajectory.csv");

                    if (!file.is_open())
                    {
                        std::cerr << "Error: Cannot create CSV file\n";
                        return;
                    }

                    file << "Time,X,Y,Z\n";
                    file << std::setprecision(15);

    
                    file << current_time << ","
                   	<< position_vector[0] << ","
                   	<< position_vector[1] << ","
                   	<< position_vector[2] << "\n";

    
    
                  while (current_time < time_window)
                  {
   
                        double dt = step;

                        if (current_time + dt > time_window)
                        {
                            dt = time_window - current_time;
                        }     

                        double velocity[3] = {};

        
                        for (int i = 0; i < 3; i++)
                        {
                            for (int j = 0; j < 3; j++)
                            {
                                velocity[i] += vector_field_function[i][j]
                                * position_vector[j];
                            }
                          }

        
                      for (int i = 0; i < 3; i++)
                      {
                        position_vector[i] += velocity[i] * dt;
                      }

                      current_time += dt;

        
                      std::cout << "Time = " << current_time;
                      std::cout << " || Coordinates: "
                      << position_vector[0] << ","
                      << position_vector[1] << ","
                      << position_vector[2] << "\n";

        
                      file << current_time << ","
                     << position_vector[0] << ","
                     << position_vector[1] << ","
                     << position_vector[2] << "\n";
                
		  }
                  file.close();
	
                  std::cout << "\nTrajectory successfully exported "
                  << "to trajectory.csv\n";
                
		}

};

