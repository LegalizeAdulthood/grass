/*
**                               
** Filename: reclass.c
**                                 
**                                  
** Author: Kurt A. Buehler           
** Date: Fri Feb 10 08:41:42 EST 1989
** Version: 1.0                        
**                                      
*/

#include <cstdio>
#include <filesystem>
#include <string>

#include "run_command.h"
#include "symtab.h"

int do_reclass(struct symtab *head)
{
    int init = 0;
    struct symtab *layer = head;
    while ((layer = index_to_att(layer, LayerAttribute, init)) != nullptr) {
        init = 1;
        char *temporary = G_tempfile();
        const std::filesystem::path rules(temporary);
        G_free(temporary);
        const std::string name = "r.binfer.tmp." + rules.filename().string();
        FILE *stream = std::fopen(rules.string().c_str(), "w");
        if (!stream) {
            G_warning("Cannot write reclassification rules to [%s]", rules.string().c_str());
            return 1;
        }
        for (const struct symtab *value = layer->next;
             value && value->s_type == ValueSymbol; value = value->next)
            std::fprintf(stream, "%s\n", value->reclass);
        std::fputs("end\n", stream);
        const int written = std::fclose(stream);

        std::fputc('.', stderr);
        const std::string reclass = "r.reclass" GRASS_EXECUTABLE_SUFFIX;
        std::snprintf(layer->reclassname, sizeof(layer->reclassname), "%s", name.c_str());
        const int status = written == 0 ?
            run_command(reclass, {reclass, std::string("input=") + layer->element.att->name,
                                  "output=" + name, "rules=" + rules.string()}) : 1;
        std::remove(rules.string().c_str());
        if (status != 0) {
            G_warning("Could not reclassify raster [%s]", layer->element.att->name);
            return 1;
        }
    }
    std::fputc('\n', stderr);
    return 0;
}

int cleanup_reclass(struct symtab *head)
{
    int init = 0;
    int status = 0;
    struct symtab *layer = head;
    const std::string remove = "g.remove" GRASS_EXECUTABLE_SUFFIX;
    std::fputs("Removing intermediate maps", stderr);
    while ((layer = index_to_att(layer, LayerAttribute, init)) != nullptr) {
        init = 1;
        if (!*layer->reclassname)
            continue;
        std::fputc('.', stderr);
        if (run_command(remove, {remove, std::string("rast=") + layer->reclassname}) != 0)
            status = 1;
    }
    std::fputc('\n', stderr);
    return status;
}
