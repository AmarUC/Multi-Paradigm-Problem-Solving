let mean values =
  let total = List.fold_left ( + ) 0 values in
  float_of_int total /. float_of_int (List.length values)

let median values =
  let sorted = List.sort compare values in
  let rec at index = function
    | [] -> failwith "index out of bounds"
    | head :: tail -> if index = 0 then head else at (index - 1) tail
  in
  let length = List.length sorted in
  if length mod 2 = 1 then float_of_int (at (length / 2) sorted)
  else
    (float_of_int (at (length / 2 - 1) sorted)
     +. float_of_int (at (length / 2) sorted)) /. 2.0

let modes values =
  let sorted = List.sort compare values in
  let rec groups current count = function
    | [] -> (match current with None -> [] | Some value -> [ (value, count) ])
    | head :: tail ->
        match current with
        | None -> groups (Some head) 1 tail
        | Some value when head = value -> groups current (count + 1) tail
        | Some value -> (value, count) :: groups (Some head) 1 tail
  in
  let frequencies = groups None 0 sorted in
  let greatest =
    List.fold_left (fun maximum (_, count) -> max maximum count) 0 frequencies
  in
  frequencies
  |> List.filter (fun (_, count) -> count = greatest)
  |> List.map fst

let () =
  let values =
    Array.to_list Sys.argv
    |> List.tl
    |> List.map (fun text ->
         try int_of_string text
         with Failure _ ->
           prerr_endline ("Error: '" ^ text ^ "' is not a valid integer.");
           exit 1)
  in
  match values with
  | [] ->
      prerr_endline ("Usage: " ^ Sys.argv.(0) ^ " INTEGER [INTEGER ...]");
      exit 1
  | _ ->
      Printf.printf "Mean: %.2f\n" (mean values);
      Printf.printf "Median: %.2f\n" (median values);
      let rendered = modes values |> List.map string_of_int |> String.concat ", " in
      Printf.printf "Mode: %s\n" rendered
