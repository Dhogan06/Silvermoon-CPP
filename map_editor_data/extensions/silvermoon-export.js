/// <reference types="@mapeditor/tiled-api" />

// ---------------------------------------------------------------------------
// Edit these to match your assets folder. All paths written to the exported
// JSON are built from these, relative to the executable's working directory.
// ---------------------------------------------------------------------------
const PATHS = {
  tilesets: "assets/tilesets", // where the exported tileset .json files live
  images: "assets/images/tilesets",          // where the tileset .png files live (adjust if different)
};

// What an "object reference" property is written as: "id" or "name".
// "id" is stable and matches the "id" written on every exported object.
const OBJECT_REFS = "id";

// Set to true to print what the script sees for each property to the Debug Console.
const DEBUG = false;

const I1 = "    ";
const I2 = I1 + I1;
const I3 = I2 + I1;
const I4 = I3 + I1;

function joinPath(dir, file) {
  return dir + "/" + file;
}

function withJsonExtension(fileName) {
  return fileName.replace(/\.[^./\\]+$/, ".json");
}

// "key":value  (no space after the colon, matching the sample)
function kv(key, value) {
  return JSON.stringify(key) + ":" + JSON.stringify(value);
}

// indent + "{" / entries joined by ",\n" / indent + "}"
function block(indent, entries) {
  return indent + "{\n" + entries.join(",\n") + "\n" + indent + "}";
}

function writeText(fileName, text) {
  const file = new TextFile(fileName, TextFile.WriteOnly);
  file.write(text);
  file.commit();
}

// ---------------------------------------------------------------------------
// Custom property handling
// ---------------------------------------------------------------------------

// Look up a custom type (enum or class) defined in the Tiled project by name.
function findPropertyType(name) {
  let list = [];
  try { if (tiled.project) list = tiled.project.propertyTypes || []; } catch (e) {}
  if (list.length === 0) {
    try { list = tiled.propertyTypes || []; } catch (e) {}
  }
  for (const t of list) {
    if (t.name === name) return t;
  }
  return null;
}

// Turn an enum's stored value into the label shown in the editor.
function enumLabel(typeName, value) {
  if (typeof value === "string") return value; // string-storage enums already hold the label

  const type = findPropertyType(typeName);
  if (DEBUG) tiled.log("enum " + typeName + " = " + value + " -> type " + JSON.stringify(type));
  if (!type || !type.values) return value;     // type not found: fall back to the raw number

  if (type.valuesAsFlags) {
    const names = [];
    for (let i = 0; i < type.values.length; i++) {
      if (value & (1 << i)) names.push(type.values[i]);
    }
    return names.join(",");
  }
  return type.values[value] !== undefined ? type.values[value] : value;
}

// Convert a Tiled property value into something JSON.stringify handles.
function plainValue(v, depth) {
  depth = depth || 0;
  if (v === null || v === undefined) return null;

  const t = typeof v;
  if (t === "boolean" || t === "number" || t === "string") return v;
  if (depth > 4) return null; // safety net against cycles

  // custom enum or class property: wrapper with a type name and a value
  if (v.typeName !== undefined && v.value !== undefined) {
    const inner = v.value;
    if (typeof inner === "object" && inner !== null) {
      return plainValue(inner, depth + 1); // class property: walk its members
    }
    return enumLabel(v.typeName, inner);   // enum property: label from the definition
  }

  // Tiled's own objects (map objects, layers, tilesets...) always have objectName.
  // Never walk these: they link back to their parents and the walk never ends.
  if (v.objectName !== undefined) {
    if (typeof v.id === "number") {
      // object reference: write the referenced object's id (or name)
      return OBJECT_REFS === "name" ? v.name : v.id;
    }
    return null; // some other Tiled object we don't know how to export
  }

  // fallback: parse "Tiled::PropertyValue(2, 6, LayerType)" if the fields aren't exposed
  const text = String(v);
  const m = /PropertyValue\(\s*(-?\d+)\s*,\s*\d+\s*,\s*([^)]+?)\s*\)/.exec(text);
  if (m) return enumLabel(m[2], parseInt(m[1], 10));

  // file property: keep the file name only
  if (v.url !== undefined) return FileInfo.fileName(String(v.url));

  // class property members: a plain JS object, safe to walk
  if (Object.getPrototypeOf(v) === Object.prototype) {
    const out = {};
    for (const k of Object.keys(v)) out[k] = plainValue(v[k], depth + 1);
    return out;
  }

  return text; // colors and anything else
}

// Returns a plain object of an asset's custom properties, or null if it has none.
function props(asset) {
  const raw = asset.properties();
  const keys = Object.keys(raw);
  if (keys.length === 0) return null;
  const out = {};
  for (const k of keys) {
    if (DEBUG) tiled.log("property " + k + " (" + typeof raw[k] + ")");
    out[k] = plainValue(raw[k]);
  }
  return out;
}

// Collision shapes from Tiled's tile collision editor, relative to the tile's top-left.
// Only rectangles for now; anything else is skipped with a warning.
function collisionShapes(tile) {
  const group = tile.objectGroup;
  if (!group) return [];
  const out = [];
  for (const o of group.objects) {
    if (o.shape !== MapObject.Rectangle) {
      tiled.warn("Tile " + tile.id + ": only rectangle collisions are exported, skipping a shape.");
      continue;
    }
    if (o.rotation !== 0) {
      tiled.warn("Tile " + tile.id + ": rotated rectangles are not supported, skipping.");
      continue;
    }
    out.push({ x: o.x, y: o.y, width: o.width, height: o.height });
  }
  return out;
}

// ---------------------------------------------------------------------------
// Tileset export
// ---------------------------------------------------------------------------

tiled.registerTilesetFormat("silvermoon-tileset", {
  name: "Silvermoon tileset",
  extension: "json",
  write(tileset, fileName) {
    try {
      const entries = [
        I1 + kv("name", tileset.name),
        I1 + kv("image", joinPath(PATHS.images, FileInfo.fileName(tileset.image))),
        I1 + kv("imageWidth", tileset.imageWidth),
        I1 + kv("imageHeight", tileset.imageHeight),
        I1 + kv("tilewidth", tileset.tileWidth),
        I1 + kv("tileheight", tileset.tileHeight),
        I1 + kv("columns", tileset.columnCount),
        I1 + kv("tilecount", tileset.tileCount),
        I1 + kv("margin", tileset.margin),
        I1 + kv("spacing", tileset.tileSpacing),
      ];

      const tilesetProps = props(tileset);
      if (tilesetProps) entries.push(I1 + kv("properties", tilesetProps));

      // per-tile data (only tiles that have properties or collision shapes)
      const tiles = [];
      for (const tile of tileset.tiles) {
        const entry = { id: tile.id };
      
        const p = props(tile);
        if (p) entry.properties = p;
      
        const c = collisionShapes(tile);
        if (c.length > 0) entry.collision = c;
      
        if (p || c.length > 0) tiles.push(entry);
      }
      if (tiles.length > 0) entries.push(I1 + kv("tiles", tiles));

      writeText(fileName, block("", entries));
    } catch (e) {
      return e.message;
    }
  },
});

// ---------------------------------------------------------------------------
// Map export
// ---------------------------------------------------------------------------

tiled.registerMapFormat("silvermoon-map", {
  name: "Silvermoon map",
  extension: "json",
  write(map, fileName) {
    try {
      if (map.orientation !== TileMap.Orthogonal) return "Only orthogonal maps are supported.";
      if (map.infinite) return "Infinite maps are not supported.";

      // firstgid per tileset, in Tiled's order
      const firstgid = {};
      const tilesetTexts = [];
      let next = 1;
      for (const ts of map.tilesets) {
        if (!ts.fileName) {
          return "Tileset '" + ts.name + "' is embedded; save it as a file first.";
        }
        firstgid[ts.name] = next;
        const jsonName = withJsonExtension(FileInfo.fileName(ts.fileName));
        tilesetTexts.push(block(I2, [
          I3 + kv("firstgid", next),
          I3 + kv("source", joinPath(PATHS.tilesets, jsonName)),
        ]));
        next += ts.tileCount;
      }

      const layerTexts = [];
      for (let i = 0; i < map.layerCount; i++) {
        const l = map.layerAt(i);
        if (!l.visible) continue; // hidden layers are not exported

        const entries = [
          I3 + kv("id", l.id),
          I3 + kv("name", l.name),
          I3 + kv("visible", true),
        ];

        if (l.isTileLayer) {
          const data = [];
          for (let y = 0; y < l.height; y++) {
            for (let x = 0; x < l.width; x++) {
              const t = l.tileAt(x, y);
              data.push(t ? firstgid[t.tileset.name] + t.id : 0);
            }
          }
          entries.push(I3 + kv("type", "tilelayer"));
          entries.push(I3 + kv("width", l.width));
          entries.push(I3 + kv("height", l.height));
          entries.push(I3 + '"data":[\n' + I4 + data.join(",") + "\n" + I3 + "]");
        } else if (l.isObjectLayer) {
          const objects = l.objects.map(o => {
            const obj = {
              id: o.id,
              name: o.name,
              type: o.className || o.type,
              x: o.x,
              y: o.y,
              width: o.width,
              height: o.height,
              rotation: o.rotation,
              point: o.shape === MapObject.Point,
            };
            const p = props(o);
            if (p) obj.properties = p;
            return obj;
          });
          entries.push(I3 + kv("type", "objectgroup"));
          entries.push(I3 + kv("objects", objects));
        } else {
          continue; // group and image layers are skipped
        }

        const layerProps = props(l);
        if (layerProps) entries.push(I3 + kv("properties", layerProps));

        layerTexts.push(block(I2, entries));
      }

      const entries = [
        I1 + kv("width", map.width),
        I1 + kv("height", map.height),
        I1 + kv("tilewidth", map.tileWidth),
        I1 + kv("tileheight", map.tileHeight),
      ];

      const mapProps = props(map);
      if (mapProps) entries.push(I1 + kv("properties", mapProps));

      entries.push(I1 + '"layers":[\n' + layerTexts.join(",\n") + "\n" + I1 + "]");
      entries.push(I1 + '"tilesets":[\n' + tilesetTexts.join(",\n") + "\n" + I1 + "]");

      writeText(fileName, block("", entries));
    } catch (e) {
      return e.message;
    }
  },
});