/// <reference types="@mapeditor/tiled-api" />

const ENUM_NAME = "map_id";

function sync_map_enum() {
    if (tiled.worlds.length === 0) {
        tiled.warn("sync_map_enum: no world is loaded, nothing to sync.");
        return;
    }

    const world = tiled.worlds[0]; // or pick by world.fileName if you have several

    // "tutorial_0.tmx" -> "tutorial_0"
    const names = world.allMaps()
        .map(entry => FileInfo.baseName(entry.fileName))
        .sort();

    if (names.length === 0) {
        tiled.warn("sync_map_enum: world has no maps, leaving " + ENUM_NAME + " unchanged.");
        return;
    }

    let type = tiled.project.findTypeByName(ENUM_NAME);
    if (!type)
        type = tiled.project.addEnumType(ENUM_NAME);

    // storageType is left at Tiled's default (string).
    type.values = names;

    tiled.log("sync_map_enum: " + names.length + " maps -> " + ENUM_NAME);
}

const action = tiled.registerAction("sync_map_enum", sync_map_enum);
action.text = "Sync Map Enum From World";

tiled.extendMenu("Edit", [{ action: "sync_map_enum" }]);