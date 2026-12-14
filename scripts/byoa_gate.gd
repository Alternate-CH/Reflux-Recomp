class_name ByoaGate
extends RefCounted

const USER_EXTRACTED := "user://extracted"

static func _has_manifest(dir_path: String) -> bool:
	var manifest := dir_path.path_join("manifest.json")
	if FileAccess.file_exists(manifest):
		return true
	var f := FileAccess.open(manifest, FileAccess.READ)
	if f != null:
		f.close()
		return true
	return false

static func resolve_extracted_dir() -> String:
	if _has_manifest(USER_EXTRACTED):
		return USER_EXTRACTED

	if OS.get_name() != "Android":
		var local_dir := OS.get_executable_path().get_base_dir().path_join("extracted")
		if _has_manifest(local_dir):
			return local_dir
		var proj_dir := ProjectSettings.globalize_path("res://extracted")
		if _has_manifest(proj_dir):
			return proj_dir

	return USER_EXTRACTED

static func verify() -> Dictionary:
	var root := resolve_extracted_dir()
	if not DirAccess.dir_exists_absolute(root) and not DirAccess.dir_exists_absolute(ProjectSettings.globalize_path(root)):
		return {
			"ok": false,
			"root": root,
			"error": "BYOA assets not imported yet.\nTap 'Import BYOA Zip' and select your byoa_assets.zip file."
		}

	if not _has_manifest(root):
		return {
			"ok": false,
			"root": root,
			"error": "Missing manifest.json in imported assets.\nTap 'Import BYOA Zip' and select a valid byoa_assets.zip."
		}

	return {"ok": true, "root": root, "error": ""}

static func import_zip(source_path: String) -> Dictionary:
	var src := FileAccess.open(source_path, FileAccess.READ)
	if src == null:
		return {"ok": false, "error": "Could not open selected file:\n%s" % source_path}

	var tmp_zip := "user://tmp_import.zip"
	var dst := FileAccess.open(tmp_zip, FileAccess.WRITE)
	if dst == null:
		src.close()
		return {"ok": false, "error": "Failed to stage temporary zip in app storage."}

	var bytes := src.get_buffer(src.get_length())
	dst.store_buffer(bytes)
	src.close()
	dst.close()

	var reader := ZIPReader.new()
	var err := reader.open(tmp_zip)
	if err != OK:
		DirAccess.remove_absolute(ProjectSettings.globalize_path(tmp_zip))
		return {"ok": false, "error": "Invalid zip archive (error %d)." % err}

	var files := reader.get_files()
	if not files.has("manifest.json"):
		reader.close()
		DirAccess.remove_absolute(ProjectSettings.globalize_path(tmp_zip))
		return {"ok": false, "error": "Zip is missing manifest.json at its root."}

	DirAccess.make_dir_recursive_absolute(ProjectSettings.globalize_path(USER_EXTRACTED))
	for rel_path in files:
		if rel_path.ends_with("/"):
			DirAccess.make_dir_recursive_absolute(ProjectSettings.globalize_path(USER_EXTRACTED.path_join(rel_path)))
			continue
		var out_path := USER_EXTRACTED.path_join(rel_path)
		DirAccess.make_dir_recursive_absolute(ProjectSettings.globalize_path(out_path.get_base_dir()))
		var out_file := FileAccess.open(out_path, FileAccess.WRITE)
		if out_file != null:
			out_file.store_buffer(reader.read_file(rel_path))
			out_file.close()

	reader.close()
	DirAccess.remove_absolute(ProjectSettings.globalize_path(tmp_zip))
	return {"ok": true, "error": ""}
