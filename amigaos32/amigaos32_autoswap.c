/*
 * AmigaOS 3.2 Installer: Volume-name driven FlashFloppy AutoSwap.
 */

#define VOLNAME_PREFIX ""
#define IMAGE_BY_NAME 1
#define HOOK_LOCK 1
#define HOOK_VOLUME_REQUEST 1
#define PRISTINE_NAMEBUF 1

#include "../shared/amigados_autoswap.c"

struct disk_image {
    const char *volume;
    const char *image;
};

enum {
    DISK_INSTALL,
    DISK_WORKBENCH,
    DISK_DISKDOCTOR,
    DISK_LOCALE_DK,
    DISK_LOCALE_DE,
    DISK_LOCALE_EN,
    DISK_LOCALE_UK,
    DISK_LOCALE_ES,
    DISK_LOCALE_FR,
    DISK_LOCALE_GR,
    DISK_LOCALE_IT,
    DISK_LOCALE_NL,
    DISK_LOCALE_NO,
    DISK_LOCALE_PL,
    DISK_LOCALE_PT,
    DISK_LOCALE_RU,
    DISK_LOCALE_SE,
    DISK_LOCALE_TR,
    DISK_LOCALE,
    DISK_EXTRAS,
    DISK_CLASSES,
    DISK_FONTS,
    DISK_STORAGE,
    DISK_BACKDROPS,
    DISK_GLOWICONS,
    DISK_MMULIBS,
    DISK_HDSETUP,
    DISK_MODULES_A500,
    DISK_MODULES_A600,
    DISK_MODULES_A1200,
    DISK_MODULES_A2000,
    DISK_MODULES_A3000,
    DISK_MODULES_A4000D,
    DISK_MODULES_A4000T,
    DISK_MODULES_CD32,
    DISK_UPDATE_323,
    DISK_CLASSES_323,
    DISK_DISKDOCTOR_323,
    DISK_EXTRAS_323,
    DISK_ICONS_4COLOR_32,
    DISK_LOCALE_323_CZ,
    DISK_LOCALE_323_DK,
    DISK_LOCALE_323_DE,
    DISK_LOCALE_323_EN,
    DISK_LOCALE_323_UK,
    DISK_LOCALE_323_ES,
    DISK_LOCALE_323_FR,
    DISK_LOCALE_323_GR,
    DISK_LOCALE_323_IT,
    DISK_LOCALE_323_NL,
    DISK_LOCALE_323_NO,
    DISK_LOCALE_323_PL,
    DISK_LOCALE_323_PT,
    DISK_LOCALE_323_RU,
    DISK_LOCALE_323_RS,
    DISK_LOCALE_323_SE,
    DISK_LOCALE_323_TR,
    DISK_MODULES_A500_323,
    DISK_MODULES_A600_323,
    DISK_MODULES_A1200_323,
    DISK_MODULES_A2000_323,
    DISK_MODULES_A3000_323,
    DISK_MODULES_A4000D_323,
    DISK_MODULES_A4000T_323,
    DISK_MODULES_CD32_323,
    NR_DISKS
};

static const struct disk_image disk_images[NR_DISKS] = {
    [DISK_INSTALL]        = { "Install3.2",        "install3.2.adf" },
    [DISK_WORKBENCH]     = { "Workbench3.2",      "workbench3.2.adf" },
    [DISK_DISKDOCTOR]    = { "DiskDoctor",        "diskdoctor.adf" },
    [DISK_LOCALE_DK]     = { "Locale-DK",         "locale-dk.adf" },
    [DISK_LOCALE_DE]     = { "Locale-DE",         "locale-de.adf" },
    [DISK_LOCALE_EN]     = { "Locale-EN",         "locale-en.adf" },
    [DISK_LOCALE_UK]     = { "Locale-UK",         "locale-uk.adf" },
    [DISK_LOCALE_ES]     = { "Locale-ES",         "locale-es.adf" },
    [DISK_LOCALE_FR]     = { "Locale-FR",         "locale-fr.adf" },
    [DISK_LOCALE_GR]     = { "Locale-GR",         "locale-gr.adf" },
    [DISK_LOCALE_IT]     = { "Locale-IT",         "locale-it.adf" },
    [DISK_LOCALE_NL]     = { "Locale-NL",         "locale-nl.adf" },
    [DISK_LOCALE_NO]     = { "Locale-NO",         "locale-no.adf" },
    [DISK_LOCALE_PL]     = { "Locale-PL",         "locale-pl.adf" },
    [DISK_LOCALE_PT]     = { "Locale-PT",         "locale-pt.adf" },
    [DISK_LOCALE_RU]     = { "Locale-RU",         "locale-ru.adf" },
    [DISK_LOCALE_SE]     = { "Locale-SE",         "locale-se.adf" },
    [DISK_LOCALE_TR]     = { "Locale-TR",         "locale-tr.adf" },
    [DISK_LOCALE]        = { "Locale",            "locale.adf" },
    [DISK_EXTRAS]        = { "Extras3.2",         "extras3.2.adf" },
    [DISK_CLASSES]       = { "Classes3.2",        "classes3.2.adf" },
    [DISK_FONTS]         = { "Fonts",             "fonts.adf" },
    [DISK_STORAGE]       = { "Storage3.2",        "storage3.2.adf" },
    [DISK_BACKDROPS]     = { "Backdrops3.2",      "backdrops3.2.adf" },
    [DISK_GLOWICONS]     = { "GlowIcons3.2",      "glowicons3.2.adf" },
    [DISK_MMULIBS]       = { "MMULibs",           "mmulibs.adf" },
    [DISK_HDSETUP]       = { "HDSetup3.2",        "hdsetup3.2.adf" },
    [DISK_MODULES_A500]  = { "ModulesA500_3.2",   "modulesa500_3.2.adf" },
    [DISK_MODULES_A600]  = { "ModulesA600_3.2",   "modulesa600_3.2.adf" },
    [DISK_MODULES_A1200] = { "ModulesA1200_3.2",  "modulesa1200_3.2.adf" },
    [DISK_MODULES_A2000] = { "ModulesA2000_3.2",  "modulesa2000_3.2.adf" },
    [DISK_MODULES_A3000] = { "ModulesA3000_3.2",  "modulesa3000_3.2.adf" },
    [DISK_MODULES_A4000D]= { "ModulesA4000D_3.2", "modulesa4000d_3.2.adf" },
    [DISK_MODULES_A4000T]= { "ModulesA4000T_3.2", "modulesa4000t_3.2.adf" },
    [DISK_MODULES_CD32]  = { "ModulesCD32_3.2",   "modulescd32_3.2.adf" },
    [DISK_UPDATE_323]    = { "Update3.2.3",        "Update3.2.3.adf" },
    [DISK_CLASSES_323]   = { "Classes3.2.3",       "Classes3.2.3.adf" },
    [DISK_DISKDOCTOR_323]= { "DiskDoctor3.2.3",    "DiskDoctor3.2.3.adf" },
    [DISK_EXTRAS_323]    = { "Extras3.2.3",        "Extras3.2.3.adf" },
    [DISK_ICONS_4COLOR_32] = { "4ColorIcons3.2",   "4ColorIcons3.2.adf" },
    [DISK_LOCALE_323_CZ] = { "Locale3.2.3-CZ",     "Locale3.2.3-CZ.adf" },
    [DISK_LOCALE_323_DK] = { "Locale3.2.3-DK",     "Locale3.2.3-DK.adf" },
    [DISK_LOCALE_323_DE] = { "Locale3.2.3-DE",     "Locale3.2.3-DE.adf" },
    [DISK_LOCALE_323_EN] = { "Locale3.2.3-EN",     "Locale3.2.3-EN.adf" },
    [DISK_LOCALE_323_UK] = { "Locale3.2.3-UK",     "Locale3.2.3-UK.adf" },
    [DISK_LOCALE_323_ES] = { "Locale3.2.3-ES",     "Locale3.2.3-ES.adf" },
    [DISK_LOCALE_323_FR] = { "Locale3.2.3-FR",     "Locale3.2.3-FR.adf" },
    [DISK_LOCALE_323_GR] = { "Locale3.2.3-GR",     "Locale3.2.3-GR.adf" },
    [DISK_LOCALE_323_IT] = { "Locale3.2.3-IT",     "Locale3.2.3-IT.adf" },
    [DISK_LOCALE_323_NL] = { "Locale3.2.3-NL",     "Locale3.2.3-NL.adf" },
    [DISK_LOCALE_323_NO] = { "Locale3.2.3-NO",     "Locale3.2.3-NO.adf" },
    [DISK_LOCALE_323_PL] = { "Locale3.2.3-PL",     "Locale3.2.3-PL.adf" },
    [DISK_LOCALE_323_PT] = { "Locale3.2.3-PT",     "Locale3.2.3-PT.adf" },
    [DISK_LOCALE_323_RU] = { "Locale3.2.3-RU",     "Locale3.2.3-RU.adf" },
    [DISK_LOCALE_323_RS] = { "Locale3.2.3-RS",     "Locale3.2.3-RS.adf" },
    [DISK_LOCALE_323_SE] = { "Locale3.2.3-SE",     "Locale3.2.3-SE.adf" },
    [DISK_LOCALE_323_TR] = { "Locale3.2.3-TR",     "Locale3.2.3-TR.adf" },
    [DISK_MODULES_A500_323]  = { "ModulesA500_3.2.3",   "ModulesA500_3.2.3.adf" },
    [DISK_MODULES_A600_323]  = { "ModulesA600_3.2.3",   "ModulesA600_3.2.3.adf" },
    [DISK_MODULES_A1200_323] = { "ModulesA1200_3.2.3",  "ModulesA1200_3.2.3.adf" },
    [DISK_MODULES_A2000_323] = { "ModulesA2000_3.2.3",  "ModulesA2000_3.2.3.adf" },
    [DISK_MODULES_A3000_323] = { "ModulesA3000_3.2.3",  "ModulesA3000_3.2.3.adf" },
    [DISK_MODULES_A4000D_323]= { "ModulesA4000D_3.2.3", "ModulesA4000D_3.2.3.adf" },
    [DISK_MODULES_A4000T_323]= { "ModulesA4000T_3.2.3", "ModulesA4000T_3.2.3.adf" },
    [DISK_MODULES_CD32_323]  = { "ModulesCD32_3.2.3",   "ModulesCD32_3.2.3.adf" },
};

struct disk_alias {
    const char *name;
    int disknr;
};

static const struct disk_alias disk_aliases[] = {
    { "Fonts3.2", DISK_FONTS },
    { "Locale3.2", DISK_LOCALE },
};

static char lower_char(char c)
{
    return ((c >= 'A') && (c <= 'Z')) ? c - 'A' + 'a' : c;
}

static bool_t strnieq(const char *a, const char *b, unsigned int n)
{
    while (n--) {
        char ca = *a++, cb = *b++;
        if (lower_char(ca) != lower_char(cb))
            return FALSE;
        if (ca == '\0')
            return TRUE;
    }
    return TRUE;
}

static bool_t token_eq(const char *token, unsigned int token_len,
                       const char *name)
{
    return (token_len == strlen(name)) && strnieq(token, name, token_len);
}

static bool_t is_name_char(char c)
{
    c = lower_char(c);
    return ((c >= 'a') && (c <= 'z'))
        || ((c >= '0') && (c <= '9'))
        || (c == '.') || (c == '-') || (c == '_');
}

static bool_t contains_name(const char *text, const char *name)
{
    const char *p;
    unsigned int len = strlen(name);

    for (p = text; *p != '\0'; p++) {
        if (((p == text) || !is_name_char(p[-1]))
            && strnieq(p, name, len)
            && !is_name_char(p[len]))
            return TRUE;
    }

    return FALSE;
}

static int disknr_from_token(const char *token, unsigned int token_len)
{
    unsigned int i;

    for (i = 0; i < NR_DISKS; i++)
        if (token_eq(token, token_len, disk_images[i].volume))
            return i;

    for (i = 0; i < sizeof(disk_aliases)/sizeof(disk_aliases[0]); i++)
        if (token_eq(token, token_len, disk_aliases[i].name))
            return disk_aliases[i].disknr;

    return -1;
}

static int disknr_from_filename(const char *name)
{
    const char *colon;

    if ((colon = strchr(name, ':')) == NULL)
        return -1;

    return disknr_from_token(name, colon - name);
}

static int disknr_from_volname(const char *volname)
{
    unsigned int i;

    for (i = 0; i < NR_DISKS; i++)
        if (contains_name(volname, disk_images[i].volume))
            return i;

    for (i = 0; i < sizeof(disk_aliases)/sizeof(disk_aliases[0]); i++)
        if (contains_name(volname, disk_aliases[i].name))
            return disk_aliases[i].disknr;

    return -1;
}

static const char *image_name_from_disknr(int disknr)
{
    return ((disknr >= 0) && (disknr < NR_DISKS))
        ? disk_images[disknr].image
        : NULL;
}

/*
 * Local variables:
 * mode: C
 * c-file-style: "Linux"
 * c-basic-offset: 4
 * tab-width: 4
 * indent-tabs-mode: nil
 * End:
 */
