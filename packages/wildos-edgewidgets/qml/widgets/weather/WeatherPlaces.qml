import QtQuick
import org.kde.plasma.plasma5support as P5Support
import org.kde.plasma.private.weather as Weather

// Finds weather places by the name the person types, through Plasma's
// weather engine: the same providers and search as the top bar's Weather
// (org.wildos.topbar WeatherLocator). Unlike the top bar it never starts
// from the time zone's city: the place comes only from what is typed.
Item {
    id: places

    // [{ name, source }] from the last search, places named exactly as
    // typed first.
    property var results: []
    property bool searching: false
    property string searchedFor: ""

    // Providers for this PC's part of the world, by the regional format's
    // country, rank first. Nothing is detected: the regional format is a
    // setting the person chose.
    readonly property string country: (Qt.locale().name.split("_")[1] || "").toUpperCase()
    readonly property var nearProviders: ({ GB: ["bbcukmet"], IE: ["bbcukmet"], DE: ["dwd"], AT: ["dwd"], CH: ["dwd"],
                                            CA: ["envcan"], US: ["noaa"] })[country] || []

    function rank(place: var, query: string): real {
        const parts = String(place.source).split("|");
        const words = String(parts[2] || "").split(",").map(w => w.trim());
        let score = words[0].toLowerCase() === query.toLowerCase() ? 2 : 0;
        if (country.length > 0 && words.length > 1 && words[words.length - 1] === country) {
            score += 1.5;
        }
        if (nearProviders.indexOf(parts[0]) >= 0) {
            score += 1;
        }
        return score;
    }

    readonly property var fallbackProviders: ["bbcukmet", "dwd", "envcan", "noaa", "wettercom"]
    readonly property var providers: {
        // { "plasma_engine_bbcukmet": "BBC Weather|bbcukmet", ... }
        const ions = ionsEngine.data["ions"];
        const ids = ions ? Object.keys(ions).map(key => String(ions[key]).split("|")[1]).filter(id => !!id) : [];
        return ids.length > 0 ? ids : fallbackProviders;
    }

    function search(text: string): void {
        const query = text.trim();
        searchedFor = query;
        if (query.length === 0) {
            searching = false;
            results = [];
            locations.clear();
            return;
        }
        searching = true;
        locations.searchLocations(query, providers);
    }

    P5Support.DataSource {
        id: ionsEngine
        engine: "weather"
        connectedSources: ["ions"]
    }

    Weather.LocationListModel {
        id: locations
        onLocationSearchDone: (success, searchString) => {
            if (searchString !== places.searchedFor) {
                return;
            }
            const list = [];
            for (let i = 0; i < locations.rowCount(); ++i) {
                const source = locations.valueForListIndex(i);
                if (source) {
                    list.push({ name: locations.nameForListIndex(i), source: source });
                }
            }
            const scored = list.map((place, i) => ({ place: place, score: places.rank(place, searchString), i: i }));
            scored.sort((a, b) => b.score - a.score || a.i - b.i);
            places.results = scored.map(s => s.place);
            places.searching = false;
        }
    }
}
