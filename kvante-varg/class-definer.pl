.vargsz {
    default = deny;
    .human(request) {
        require trusted_host_identity;
        require host_open;
        require user_authorized;
        require operation in (observe,propose,present);
        yield admitted;
    }into(≡);
    .export(request) {
        require human(request) == admitted;
        require output == authorized_display;
        require operation == present;
        require export_authorized;
        yield admitted;
    }into(≡);
    .Sz(host) { yield closed; };
}into(≡);
