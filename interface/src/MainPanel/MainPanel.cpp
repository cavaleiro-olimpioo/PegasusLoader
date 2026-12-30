#include <iostream>
#include <sstream>
#include <sys/ioctl.h>
#include <unistd.h>
#include <vector>
#include "../Util.cpp"

class MainPanel{
    private:
        static int draw_panel(std::string art, int linha, int coluna){
            std::istringstream input(art);
            std::string text;
            while (std::getline(input, text)){
                std::cout << "\033[" << linha << ';' << coluna << 'H' << text;
                linha++;
            }
            return linha;
        }

        static void clearScreen(){
            std::cout << "\033[2J\033[H" << std::flush;
        }

    public:
        static void main_panel(const auto& w, int margin, std::string PegasusSymbol, std::string PegasusTitle){
            clearScreen();
            int partida_init = 12;

            std::vector<std::string> line_infos;

            std::string distro = Util::distro();
            std::string cpu = Util::cpu();
            std::string gpu = Util::gpu();
            std::string ram = Util::ram();

            line_infos.push_back("\033[36;10mISO\033[m: " + distro);
            line_infos.push_back("\033[36;10mCPU\033[m: " + cpu);
            line_infos.push_back("\033[36;10mGPU\033[m: " + gpu);
            line_infos.push_back("\033[36;10mMemória RAM\033[m: " + ram);
            line_infos.push_back("\033[36;10mVersão do sistema\033[m: 0.0.0");
            line_infos.push_back("\033[36;10mIdioma do sistema\033[m: pt_br");
            line_infos.push_back("\033[36;10mnodes configurados\033[m: 0");

            int initial_line1 = draw_panel(std::string("\033[36;1m" + PegasusSymbol + "\033[m"), 1, 1 + margin);
            int initial_line2 = draw_panel(std::string("\033[36;1m" + PegasusTitle + "\033[m"), 1, (1 + 40));

            int count = 0;
            int sizeofInfos = 0;
            for(std::string line : line_infos){
                if (line.size() > sizeofInfos){
                    sizeofInfos = line.size();
                }
            }
            
            draw_panel(std::string(sizeofInfos, '='), partida_init - 1, (w.ws_col - ( sizeofInfos + margin)));
            for(std::string line : line_infos){
                
                int final_line1 = draw_panel(line, partida_init + count, (w.ws_col - ( (sizeofInfos - 4) + margin)));
                count++;
            }
            draw_panel(std::string(sizeofInfos, '='), partida_init + count, (w.ws_col - ( sizeofInfos + margin)));

            std::cout << "\033[" << std::max(initial_line1, initial_line2) << ";1H" << std::flush;

        }
};