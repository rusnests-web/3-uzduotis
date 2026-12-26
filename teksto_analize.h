#ifndef TEKSTO_ANALIZE_H
#define TEKSTO_ANALIZE_H

#include <cstddef>
#include <iosfwd>
#include <map>
#include <set>
#include <string>
#include <vector>

struct Zodis
{
    std::size_t kiekis;
    std::set<std::size_t> eilutes;
    
    Zodis() : kiekis(0) {} 
};

struct Url
{
    std::string adresas;
    std::size_t eilute;
};

struct Rezultatai
{
    std::map<std::string, Zodis> zodziai;
    std::vector<Url> url;
};

std::vector<std::string> zodziu_isskyrimas(const std::string& eilute);
std::vector<std::string> url_paieska(const std::string& eilute);

Rezultatai teksto_analize(std::istream& ivedimas);

void pasikartojantys_zodziai(std::ostream& isvedimas, const Rezultatai& rezultatai);
void zodziu_eilutes(std::ostream& isvedimas, const Rezultatai& rezultatai);
void url_isvedimas(std::ostream& isvedimas, const Rezultatai& rezultatai);

#endif