#include "teksto_analize.h"

#include <istream>
#include <memory>
#include <ostream>
#include <regex>
#include <stdexcept>

#include <unicode/brkiter.h>
#include <unicode/locid.h>
#include <unicode/normalizer2.h>
#include <unicode/stringpiece.h>
#include <unicode/unistr.h>
#include <unicode/ubrk.h>
#include <unicode/utypes.h>

std::vector<std::string> zodziu_isskyrimas(const std::string& eilute)
{
    UErrorCode status = U_ZERO_ERROR;
    std::unique_ptr<icu::BreakIterator> skirstytuvas(
        icu::BreakIterator::createWordInstance(icu::Locale::getRoot(), status));

    if (U_FAILURE(status) || !skirstytuvas) {
        throw std::runtime_error("Nepavyko sukurti Unicode zodziu skirstytuvo");
    }

    const icu::Normalizer2* normalizatorius =
        icu::Normalizer2::getNFCInstance(status);

    if (U_FAILURE(status) || !normalizatorius) {
        throw std::runtime_error("Nepavyko sukurti Unicode normalizatoriaus");
    }

    const icu::UnicodeString tekstas = icu::UnicodeString::fromUTF8(
        icu::StringPiece(eilute.data(), static_cast<int32_t>(eilute.size())));

    skirstytuvas->setText(tekstas);

    std::vector<std::string> zodziai;
    int32_t pradzia = skirstytuvas->first();

    for (int32_t pabaiga = skirstytuvas->next();
         pabaiga != icu::BreakIterator::DONE;
         pradzia = pabaiga, pabaiga = skirstytuvas->next()) {
        if (skirstytuvas->getRuleStatus() < UBRK_WORD_LETTER) {
            continue;
        }

        icu::UnicodeString zodis;
        normalizatorius->normalize(
            tekstas.tempSubStringBetween(pradzia, pabaiga), zodis, status);
            if (U_FAILURE(status)) {
            throw std::runtime_error("Nepavyko normalizuoti Unicode zodzio");
        }

        zodis.foldCase();

        std::string utf8;
        zodis.toUTF8String(utf8);
        zodziai.push_back(utf8);
    }

    return zodziai;
}

std::vector<std::string> url_paieska(const std::string& eilute)
{
    static const std::regex url_pattern(
        R"URL((?:https?://|www\.)[A-Za-z0-9.-]+\.[A-Za-z]{2,}(?::[0-9]+)?(?:[/?#][^\s<>"']*)?|(?:[A-Za-z0-9-]+\.)+[A-Za-z]{2,}(?::[0-9]+)?(?:[/?#][^\s<>"']*)?)URL",
        std::regex::icase);

    std::vector<std::string> adresai;

    for (std::sregex_iterator it(eilute.begin(), eilute.end(), url_pattern), end;
         it != end; ++it) {
        std::string adresas = it->str();

        while (!adresas.empty() &&
               std::string(".,;:!?)]}").find(adresas.back()) != std::string::npos) {
            adresas.pop_back();
        }

        if (!adresas.empty()) {
            adresai.push_back(adresas);
        }
    }

    return adresai;
}

Rezultatai teksto_analize(std::istream& ivedimas)
{
    Rezultatai rezultatai;
    std::string eilute;
    std::size_t eilutes_nr = 0;

    while (std::getline(ivedimas, eilute)) {
        ++eilutes_nr;

        const std::vector<std::string> zodziai = zodziu_isskyrimas(eilute);
        for (const std::string& zodis : zodziai) {
            Zodis& info = rezultatai.zodziai[zodis];
            ++info.kiekis;
            info.eilutes.insert(eilutes_nr); 
        }

        const std::vector<std::string> adresai = url_paieska(eilute);
        for (const std::string& adresas : adresai) {
            rezultatai.url.push_back(Url{adresas, eilutes_nr});
        }
    }

    if (ivedimas.bad()) {
        throw std::runtime_error("Klaida: nepavyko nuskaityti teksto failo");
    }

    return rezultatai;
}

void pasikartojantys_zodziai(std::ostream& isvedimas, const Rezultatai& rezultatai)
{
    isvedimas << "Zodis | Kiekis\n";
    for (const auto& irasas : rezultatai.zodziai) {
        if (irasas.second.kiekis > 1) {
            isvedimas << irasas.first << " | " << irasas.second.kiekis << '\n';
        }
    }
}

void zodziu_eilutes(std::ostream& isvedimas, const Rezultatai& rezultatai)
{
    isvedimas << "Zodis | Eilutes, kuriose paminetas\n";
    for (const auto& irasas : rezultatai.zodziai) {
        if (irasas.second.kiekis <= 1) {
            continue;
        }

        isvedimas << irasas.first << " | ";
        bool pirma = true;

        for (std::size_t eilute : irasas.second.eilutes) {
            if (!pirma) {
                isvedimas << ",";
            }
            isvedimas << eilute;
            pirma = false;
        }
        isvedimas << '\n';
    }
}

void url_isvedimas(std::ostream& isvedimas, const Rezultatai& rezultatai)
{
    isvedimas << "Eilute | URL\n";
    for (const Url& irasas : rezultatai.url) {
        isvedimas << irasas.eilute << " | " << irasas.adresas << '\n';
    }
}